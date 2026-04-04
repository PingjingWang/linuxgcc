// studylog 入口：解析命令行第一个词为「子命令」，再交给各 cmd_*.cpp

#include "cli.hpp"
#include "cmd_blog.hpp"
#include "cmd_log.hpp"
#include "cmd_todo.hpp"
#include "paths.hpp"

#include <iostream>
#include <string_view>

namespace {

// 判断是否是「请求帮助」的全局选项（与子命令 help 二选一即可）
bool is_help_flag(std::string_view s) {
    return s == "-h" || s == "--help";
}

}  // namespace

int main(int argc, char** argv) {
    // argc：参数个数（含程序名）；argv[0] 一般是可执行文件路径
    if (argc <= 1) {
        print_usage();
        return 0;
    }

    const std::string_view first{argv[1]};
    if (is_help_flag(first) || first == "help") {
        print_usage();
        return 0;
    }

    // 后续子命令要写 logs/、docs/，必须先定位仓库根（含 CMakeLists.txt 与 docs/）
    const auto root = find_repo_root();
    if (!root) {
        std::cerr << "找不到仓库根目录（需包含 CMakeLists.txt 与 docs/）。请在仓库内运行。\n";
        return 1;
    }

    // argv+1：丢掉程序名，让下游看到的 argv[0] 是子命令名「log」「blog」…
    if (first == "log") {
        return run_log(argc - 1, argv + 1, *root);
    }
    if (first == "blog") {
        return run_blog(argc - 1, argv + 1, *root);
    }
    if (first == "todo") {
        return run_todo(argc - 1, argv + 1, *root);
    }

    std::cerr << "未知命令: " << first << '\n';
    print_usage();
    return 2;
}
