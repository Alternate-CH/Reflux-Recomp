#include "platform_paths.hpp"

#include <cstdlib>
#include <filesystem>

#if defined(__ANDROID__)
#include <SDL.h>
#endif

namespace fs = std::filesystem;

namespace reflux {

std::string get_extracted_assets_dir() {
#if defined(__SWITCH__)
    return "sdmc:/switch/Reflux-Recomp/extracted";
#elif defined(__ANDROID__)
    if (const char* ext = SDL_AndroidGetExternalStoragePath()) {
        return (fs::path(ext) / "extracted").string();
    }
    if (const char* internal = SDL_AndroidGetInternalStoragePath()) {
        return (fs::path(internal) / "extracted").string();
    }
    return "extracted";
#else
    fs::path local_dir = fs::current_path() / "extracted";
    if (fs::exists(local_dir)) {
        return local_dir.string();
    }
    if (const char* xdg = std::getenv("XDG_DATA_HOME")) {
        return (fs::path(xdg) / "Reflux-Recomp" / "extracted").string();
    }
    if (const char* home = std::getenv("HOME")) {
        return (fs::path(home) / ".local" / "share" / "Reflux-Recomp" / "extracted").string();
    }
    return local_dir.string();
#endif
}

} // namespace reflux
