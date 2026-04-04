#pragma once

#include <filesystem>

// 处理子命令 blog（argv[0] 应为 "blog"），例如 blog new <slug>
int run_blog(int argc, char** argv, const std::filesystem::path& repo_root);
