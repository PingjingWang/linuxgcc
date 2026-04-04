#pragma once

#include <filesystem>

// 处理子命令 todo：add / list / done，数据文件在 data/todos.txt
int run_todo(int argc, char** argv, const std::filesystem::path& repo_root);
