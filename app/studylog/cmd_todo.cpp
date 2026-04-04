#include "cmd_todo.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace {

std::string join_args(int argc, char** argv, int start) {
    if (start >= argc) {
        return {};
    }
    std::ostringstream oss;
    for (int i = start; i < argc; ++i) {
        if (i > start) {
            oss << ' ';
        }
        oss << argv[i];
    }
    return oss.str();
}

// 把整个待办文件读成行列表（文件不存在则得到空 vector）
std::vector<std::string> read_lines(const std::filesystem::path& path) {
    std::vector<std::string> lines;
    std::ifstream in(path);
    if (!in) {
        return lines;
    }
    std::string line;
    while (std::getline(in, line)) {
        lines.push_back(line);
    }
    return lines;
}

// 覆盖写回：一行一条待办；末尾保留换行便于下次追加
bool write_lines(const std::filesystem::path& path, const std::vector<std::string>& lines) {
    std::ofstream out(path, std::ios::trunc);
    if (!out) {
        return false;
    }
    for (std::size_t i = 0; i < lines.size(); ++i) {
        out << lines[i];
        if (i + 1 < lines.size()) {
            out << '\n';
        }
    }
    if (!lines.empty()) {
        out << '\n';
    }
    return static_cast<bool>(out);
}

}  // namespace

// 约定：argv[0]=="todo"，argv[1] 为 add / list / done
int run_todo(int argc, char** argv, const std::filesystem::path& repo_root) {
    if (argc < 2) {
        std::cerr << "用法: studylog todo add <任务> | todo list | todo done <序号>\n";
        return 1;
    }

    namespace fs = std::filesystem;
    const fs::path data_dir = repo_root / "data";
    std::error_code ec;
    fs::create_directories(data_dir, ec);
    if (ec) {
        std::cerr << "无法创建目录: " << data_dir.string() << " — " << ec.message() << '\n';
        return 1;
    }
    const fs::path todo_path = data_dir / "todos.txt";

    const std::string_view sub{argv[1]};
    if (sub == "add") {
        const std::string task = join_args(argc, argv, 2);
        if (task.empty()) {
            std::cerr << "用法: studylog todo add <任务>\n";
            return 1;
        }
        std::ofstream out(todo_path, std::ios::app);
        if (!out) {
            std::cerr << "无法打开: " << todo_path.string() << '\n';
            return 1;
        }
        out << task << '\n';
        return 0;
    }

    if (sub == "list") {
        const auto lines = read_lines(todo_path);
        if (lines.empty()) {
            std::cout << "(无待办)\n";
            return 0;
        }
        for (std::size_t i = 0; i < lines.size(); ++i) {
            std::cout << (i + 1) << ". " << lines[i] << '\n';
        }
        return 0;
    }

    if (sub == "done") {
        if (argc < 3) {
            std::cerr << "用法: studylog todo done <序号>\n";
            return 1;
        }
        int n = 0;
        try {
            n = std::stoi(std::string{argv[2]});  // 把 C 字符串转成整数
        } catch (...) {
            std::cerr << "序号必须是正整数。\n";
            return 1;
        }
        if (n < 1) {
            std::cerr << "序号必须是正整数。\n";
            return 1;
        }
        auto lines = read_lines(todo_path);
        if (static_cast<std::size_t>(n) > lines.size()) {
            std::cerr << "无效序号。\n";
            return 1;
        }
        // list 显示从 1 开始，erase 下标要减 1
        lines.erase(lines.begin() + static_cast<std::ptrdiff_t>(n - 1));
        if (!write_lines(todo_path, lines)) {
            std::cerr << "无法写入: " << todo_path.string() << '\n';
            return 1;
        }
        return 0;
    }

    std::cerr << "未知 todo 子命令。用法: studylog todo add|list|done ...\n";
    return 1;
}
