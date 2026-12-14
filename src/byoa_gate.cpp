#include "byoa_gate.hpp"
#include "platform_paths.hpp"

#include <filesystem>

namespace fs = std::filesystem;

namespace reflux {

ByoaStatus check_byoa_gate() {
    ByoaStatus status;
    status.asset_root = get_extracted_assets_dir();

    std::error_code ec;
    fs::path root(status.asset_root);

    if (!fs::exists(root, ec) || !fs::is_directory(root, ec)) {
        status.error_message =
            "BYOA assets not found at: " + status.asset_root +
            "\nProvide your own game files and run the PC extractor first.";
        return status;
    }

    bool has_real_files = false;
    for (const auto& entry : fs::directory_iterator(root, ec)) {
        if (entry.path().filename() != ".gitkeep") {
            has_real_files = true;
            break;
        }
    }

    if (!has_real_files) {
        status.error_message =
            "BYOA directory is empty: " + status.asset_root +
            "\nExtract your own Drunken Goddess Reflux assets before launching.";
        return status;
    }

    fs::path manifest = root / "manifest.json";
    if (!fs::exists(manifest, ec)) {
        status.error_message =
            "Missing asset manifest: " + manifest.string() +
            "\nRe-run the BYOA extractor to generate manifest.json.";
        return status;
    }

    status.ok = true;
    return status;
}

} // namespace reflux
