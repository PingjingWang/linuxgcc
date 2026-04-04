#include "paths.hpp"

// 从当前工作目录一层层往父目录走，直到同时看到顶层 CMakeLists.txt 和 docs/ 文件夹
std::optional<std::filesystem::path> find_repo_root() {
    namespace fs = std::filesystem;
    fs::path p = fs::current_path();  // 进程当前工作目录（你运行 studylog 时所在的目录）
    for (;;) {
        if (fs::is_regular_file(p / "CMakeLists.txt") && fs::is_directory(p / "docs")) {
            return p;
        }
        // 已到文件系统根，再往上没有父目录，停止
        if (!p.has_parent_path() || p == p.root_path()) {
            break;
        }
        p = p.parent_path();
    }
    return std::nullopt;
}
