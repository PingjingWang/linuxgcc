#pragma once

#include <filesystem>
#include <optional>

// 从当前工作目录向上查找「同时含 CMakeLists.txt 与 docs/」的目录，作为仓库根；找不到返回空
std::optional<std::filesystem::path> find_repo_root();
