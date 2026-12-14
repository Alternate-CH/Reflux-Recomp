#include "byoa_gate.hpp"
#include "video_player.hpp"

#include <SDL.h>
#include <algorithm>
#include <filesystem>

#if defined(__SWITCH__)
#include <switch.h>
#endif

namespace fs = std::filesystem;

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER) != 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_Init failed: %s", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Reflux-Recomp (BYOA)",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1280,
        720,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );
    if (!window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateWindow failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    const reflux::ByoaStatus byoa = reflux::check_byoa_gate();
    reflux::VideoPlayer test_player;

    if (!byoa.ok) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s", byoa.error_message.c_str());
#if !defined(__SWITCH__)
        SDL_ShowSimpleMessageBox(
            SDL_MESSAGEBOX_ERROR,
            "BYOA Assets Required",
            byoa.error_message.c_str(),
            window
        );
#endif
    } else {
        SDL_Log("BYOA gate passed. Asset root: %s", byoa.asset_root.c_str());
        fs::path test_gif = fs::path(byoa.asset_root) / "test.gif";
        if (!fs::exists(test_gif)) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "test.gif not found at: %s", test_gif.string().c_str());
        } else if (renderer) {
            if (test_player.open(test_gif.string(), renderer, true)) {
                SDL_Log("Loaded test GIF: %s (%dx%d)", test_gif.string().c_str(),
                        test_player.width(), test_player.height());
            } else {
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to open test GIF: %s", test_gif.string().c_str());
            }
        }
    }

    bool running = true;
    SDL_Event event;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            } else if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
                running = false;
            } else if (event.type == SDL_CONTROLLERBUTTONDOWN &&
                       event.cbutton.button == SDL_CONTROLLER_BUTTON_START) {
                running = false;
            }
        }

        if (renderer) {
            if (!byoa.ok) {
                SDL_SetRenderDrawColor(renderer, 95, 18, 28, 255);
                SDL_RenderClear(renderer);
            } else {
                SDL_SetRenderDrawColor(renderer, 18, 16, 24, 255);
                SDL_RenderClear(renderer);

                if (test_player.is_open()) {
                    test_player.update(SDL_GetTicks());
                    int win_w = 1280, win_h = 720;
                    SDL_GetRendererOutputSize(renderer, &win_w, &win_h);

                    float scale = std::min(
                        static_cast<float>(win_w) / static_cast<float>(test_player.width()),
                        static_cast<float>(win_h) / static_cast<float>(test_player.height())
                    );
                    if (scale > 1.0f) scale = 1.0f;
                    int draw_w = static_cast<int>(test_player.width() * scale);
                    int draw_h = static_cast<int>(test_player.height() * scale);

                    SDL_Rect dst{
                        (win_w - draw_w) / 2,
                        (win_h - draw_h) / 2,
                        draw_w,
                        draw_h
                    };
                    test_player.render(renderer, &dst);
                }
            }
            SDL_RenderPresent(renderer);
        }
    }

    test_player.close();
    if (renderer) {
        SDL_DestroyRenderer(renderer);
    }
    SDL_DestroyWindow(window);
    SDL_Quit();
    return byoa.ok ? 0 : 1;
}