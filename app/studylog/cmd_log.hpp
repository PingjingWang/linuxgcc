#pragma once

#include <filesystem>

// 处理子命令 log（此时 argv[0] 应为 "log"）。成功返回 0，失败返回非 0
int run_log(int argc, char** argv, const std::filesystem::path& repo_root);
