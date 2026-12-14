#include "video_player.hpp"

#include <SDL.h>

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/error.h>
#include <libavutil/imgutils.h>
#include <libswscale/swscale.h>
}

namespace reflux {

static void log_ffmpeg_err(const char* step, int err) {
    char buf[128]{};
    av_strerror(err, buf, sizeof(buf));
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "VideoPlayer %s failed: %s (%d)", step, buf, err);
}

VideoPlayer::~VideoPlayer() {
    close();
}

bool VideoPlayer::open_input() {
    if (codec_ctx_) {
        avcodec_free_context(&codec_ctx_);
    }
    if (fmt_ctx_) {
        avformat_close_input(&fmt_ctx_);
    }
    video_stream_idx_ = -1;

    int ret = avformat_open_input(&fmt_ctx_, path_.c_str(), nullptr, nullptr);
    if (ret < 0) {
        log_ffmpeg_err("avformat_open_input", ret);
        return false;
    }

    ret = avformat_find_stream_info(fmt_ctx_, nullptr);
    if (ret < 0) {
        log_ffmpeg_err("avformat_find_stream_info", ret);
        return false;
    }

    for (unsigned i = 0; i < fmt_ctx_->nb_streams; ++i) {
        if (fmt_ctx_->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
            video_stream_idx_ = static_cast<int>(i);
            break;
        }
    }
    if (video_stream_idx_ < 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "VideoPlayer: no video stream in %s", path_.c_str());
        return false;
    }

    const AVStream* stream = fmt_ctx_->streams[video_stream_idx_];
    const AVCodecParameters* params = stream->codecpar;
    const AVCodec* codec = avcodec_find_decoder(params->codec_id);
    if (!codec) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "VideoPlayer: decoder not found for codec_id=%d", params->codec_id);
        return false;
    }

    codec_ctx_ = avcodec_alloc_context3(codec);
    if (!codec_ctx_ || avcodec_parameters_to_context(codec_ctx_, params) < 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "VideoPlayer: avcodec_parameters_to_context failed");
        return false;
    }

    ret = avcodec_open2(codec_ctx_, codec, nullptr);
    if (ret < 0) {
        log_ffmpeg_err("avcodec_open2", ret);
        return false;
    }
    return true;
}

bool VideoPlayer::open(const std::string& path, SDL_Renderer* renderer, bool loop) {
    close();
    path_ = path;
    loop_ = loop;

    if (!open_input()) {
        close();
        return false;
    }

    const AVStream* stream = fmt_ctx_->streams[video_stream_idx_];

    width_ = codec_ctx_->width;
    height_ = codec_ctx_->height;

    if (stream->avg_frame_rate.num > 0 && stream->avg_frame_rate.den > 0) {
        double fps = av_q2d(stream->avg_frame_rate);
        if (fps > 0.1 && fps < 240.0) {
            default_delay_ms_ = static_cast<Uint32>(1000.0 / fps);
        }
    }

    frame_ = av_frame_alloc();
    rgba_frame_ = av_frame_alloc();
    packet_ = av_packet_alloc();

    rgba_frame_->format = AV_PIX_FMT_RGBA;
    rgba_frame_->width = width_;
    rgba_frame_->height = height_;
    av_frame_get_buffer(rgba_frame_, 32);

    sws_ctx_ = sws_getContext(
        width_, height_, codec_ctx_->pix_fmt,
        width_, height_, AV_PIX_FMT_RGBA,
        SWS_BILINEAR, nullptr, nullptr, nullptr
    );
    if (!sws_ctx_) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "VideoPlayer: sws_getContext failed (pix_fmt=%d)", codec_ctx_->pix_fmt);
        close();
        return false;
    }

    texture_ = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA32,
        SDL_TEXTUREACCESS_STREAMING,
        width_,
        height_
    );
    if (!texture_) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "VideoPlayer: SDL_CreateTexture failed: %s", SDL_GetError());
        close();
        return false;
    }

    SDL_SetTextureBlendMode(texture_, SDL_BLENDMODE_BLEND);
    next_frame_ms_ = SDL_GetTicks();
    if (!decode_next_frame()) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "VideoPlayer: failed to decode first frame of %s", path.c_str());
        close();
        return false;
    }
    return true;
}

bool VideoPlayer::update(Uint32 now_ms) {
    if (!is_open()) {
        return false;
    }
    if (now_ms < next_frame_ms_) {
        return true;
    }
    return decode_next_frame();
}

bool VideoPlayer::decode_next_frame() {
    if (!fmt_ctx_ || !codec_ctx_) {
        return false;
    }

    bool rewound = false;
    while (true) {
        int ret = av_read_frame(fmt_ctx_, packet_);
        if (ret < 0) {
            if (!loop_ || rewound) {
                log_ffmpeg_err("av_read_frame", ret);
                return false;
            }
            rewound = true;
            if (av_seek_frame(fmt_ctx_, video_stream_idx_, 0, AVSEEK_FLAG_BACKWARD) >= 0) {
                avcodec_flush_buffers(codec_ctx_);
            } else if (!open_input()) {
                return false;
            }
            continue;
        }

        if (packet_->stream_index == video_stream_idx_) {
            int send_ret = avcodec_send_packet(codec_ctx_, packet_);
            if (send_ret < 0 && send_ret != AVERROR(EAGAIN)) {
                log_ffmpeg_err("avcodec_send_packet", send_ret);
                av_packet_unref(packet_);
                return false;
            }
            if (avcodec_receive_frame(codec_ctx_, frame_) == 0) {
                    sws_scale(
                        sws_ctx_,
                        frame_->data, frame_->linesize,
                        0, height_,
                        rgba_frame_->data, rgba_frame_->linesize
                    );
                    SDL_UpdateTexture(
                        texture_,
                        nullptr,
                        rgba_frame_->data[0],
                        rgba_frame_->linesize[0]
                    );

                    const AVStream* stream = fmt_ctx_->streams[video_stream_idx_];
                    Uint32 delay_ms = default_delay_ms_;
                    if (frame_->duration > 0) {
                        double sec = frame_->duration * av_q2d(stream->time_base);
                        if (sec > 0.004 && sec < 5.0) {
                            delay_ms = static_cast<Uint32>(sec * 1000.0);
                        }
                    }
                    next_frame_ms_ = SDL_GetTicks() + delay_ms;

                    av_packet_unref(packet_);
                    return true;
            }
        }
        av_packet_unref(packet_);
    }
}

void VideoPlayer::render(SDL_Renderer* renderer, const SDL_Rect* dst) {
    if (texture_) {
        SDL_RenderCopy(renderer, texture_, nullptr, dst);
    }
}

void VideoPlayer::close() {
    if (texture_) {
        SDL_DestroyTexture(texture_);
        texture_ = nullptr;
    }
    if (sws_ctx_) {
        sws_freeContext(sws_ctx_);
        sws_ctx_ = nullptr;
    }
    if (packet_) {
        av_packet_free(&packet_);
    }
    if (rgba_frame_) {
        av_frame_free(&rgba_frame_);
    }
    if (frame_) {
        av_frame_free(&frame_);
    }
    if (codec_ctx_) {
        avcodec_free_context(&codec_ctx_);
    }
    if (fmt_ctx_) {
        avformat_close_input(&fmt_ctx_);
    }
    video_stream_idx_ = -1;
    width_ = 0;
    height_ = 0;
}

} // namespace reflux