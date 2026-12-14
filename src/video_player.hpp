#pragma once

#include <SDL.h>
#include <cstdint>
#include <string>

struct AVFormatContext;
struct AVCodecContext;
struct AVFrame;
struct AVPacket;
struct SwsContext;

namespace reflux {

// FFmpeg -> SDL_Texture decoder supporting transparent animated GIFs and MP4s.
class VideoPlayer {
public:
    VideoPlayer() = default;
    ~VideoPlayer();

    VideoPlayer(const VideoPlayer&) = delete;
    VideoPlayer& operator=(const VideoPlayer&) = delete;

    bool open(const std::string& path, SDL_Renderer* renderer, bool loop = true);
    bool update(Uint32 now_ms);
    void render(SDL_Renderer* renderer, const SDL_Rect* dst = nullptr);
    void close();

    int width() const { return width_; }
    int height() const { return height_; }
    bool is_open() const { return fmt_ctx_ != nullptr; }

private:
    bool open_input();
    bool decode_next_frame();

    std::string path_;
    AVFormatContext* fmt_ctx_ = nullptr;
    AVCodecContext* codec_ctx_ = nullptr;
    AVFrame* frame_ = nullptr;
    AVFrame* rgba_frame_ = nullptr;
    AVPacket* packet_ = nullptr;
    SwsContext* sws_ctx_ = nullptr;
    SDL_Texture* texture_ = nullptr;

    int video_stream_idx_ = -1;
    int width_ = 0;
    int height_ = 0;
    bool loop_ = true;
    Uint32 next_frame_ms_ = 0;
    Uint32 default_delay_ms_ = 33;
};

} // namespace reflux
