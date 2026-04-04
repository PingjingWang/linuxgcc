#include "cmd_log.hpp"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

namespace {

// 把 argv[start] 到末尾用空格拼成一条字符串（用于 log add 后面多词消息）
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

// 当前本地时间的可读字符串，写入日志前缀
std::string format_timestamp() {
    using clock = std::chrono::system_clock;
    const std::time_t t = clock::to_time_t(clock::now());
    std::tm tm_buf{};
#if defined(_WIN32)
    gmtime_s(&tm_buf, &t);
#else
    localtime_r(&t, &tm_buf);  // Linux：线程安全的本地时间分解
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

}  // namespace

// 约定：argv[0]=="log"，argv[1] 应为 "add"，后面是消息
int run_log(int argc, char** argv, const std::filesystem::path& repo_root) {
    if (argc < 2) {
        std::cerr << "用法: studylog log add <消息>\n";
        return 1;
    }
    const std::string_view sub{argv[1]};
    if (sub != "add") {
        std::cerr << "未知 log 子命令。用法: studylog log add <消息>\n";
        return 1;
    }
    const std::string message = join_args(argc, argv, 2);
    if (message.empty()) {
        std::cerr << "用法: studylog log add <消息>\n";
        return 1;
    }

    const auto log_path = repo_root / "logs" / "studylog-cli.md";
    // app：追加模式；文件不存在会创建
    std::ofstream out(log_path, std::ios::app);
    if (!out) {
        std::cerr << "无法打开日志文件: " << log_path.string() << '\n';
        return 1;
    }
    out << "- " << format_timestamp() << " — " << message << '\n';
    return 0;
}
