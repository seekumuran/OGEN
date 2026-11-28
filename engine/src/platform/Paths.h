#pragma once
// Engine-private: per-OS file-system locations (std::filesystem everywhere else).
#include <filesystem>

namespace Ogen::Platform::Paths {
    std::filesystem::path ExecutableDirectory();   // falls back to the working directory
    // Per-user cache root: %LOCALAPPDATA%\Ogen (Windows), ~/Library/Caches/Ogen (macOS),
    // $XDG_CACHE_HOME/ogen or ~/.cache/ogen (Linux). Empty if none can be determined.
    std::filesystem::path UserCacheDirectory();
    // Per-user data root (see Ogen/Platform/System.h UserDataDirectory).
    std::filesystem::path UserDataDirectory();
}
