#pragma once

#include <string>

namespace reflux {

struct ByoaStatus {
    bool ok = false;
    std::string asset_root;
    std::string error_message;
};

// Verifies that extracted BYOA assets exist before allowing the game to start.
ByoaStatus check_byoa_gate();

} // namespace reflux
