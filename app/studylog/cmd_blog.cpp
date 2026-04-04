#include "cmd_blog.hpp"

#include <chrono>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

namespace {

// slug：文件名用的小写标识，只允许 a-z、0-9、连字符，避免路径注入
bool is_valid_slug(std::string_view s) {
    if (s.empty()) {
        return false;
    }
    for (char c : s) {
        if (!(std::islower(static_cast<unsigned char>(c)) || std::isdigit(static_cast<unsigned char>(c)) ||
              c == '-')) {
            return false;
        }
    }
    return true;
}

// 把 my-first-post 转成简单标题（首字母大写、连字符变空格）
std::string slug_to_title(std::string_view slug) {
    std::string t(slug);
    for (char& c : t) {
        if (c == '-') {
            c = ' ';
        }
    }
    if (!t.empty()) {
        t[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(t[0])));
    }
    return t;
}

// front matter 里的 date 用 ISO 日期 YYYY-MM-DD
std::string format_date_iso() {
    using clock = std::chrono::system_clock;
    const std::time_t t = clock::to_time_t(clock::now());
    std::tm tm_buf{};
#if defined(_WIN32)
    gmtime_s(&tm_buf, &t);
#else
    localtime_r(&t, &tm_buf);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%Y-%m-%d");
    return oss.str();
}

}  // namespace

// 约定：argv[0]=="blog"，argv[1]=="new"，argv[2] 为 slug
int run_blog(int argc, char** argv, const std::filesystem::path& repo_root) {
    if (argc < 2) {
        std::cerr << "用法: studylog blog new <slug>\n";
        return 1;
    }
    const std::string_view sub{argv[1]};
    if (sub != "new") {
        std::cerr << "未知 blog 子命令。用法: studylog blog new <slug>\n";
        return 1;
    }
    if (argc < 3 || std::string_view{argv[2]}.empty()) {
        std::cerr << "用法: studylog blog new <slug>\n";
        return 1;
    }
    const std::string_view slug{argv[2]};
    if (!is_valid_slug(slug)) {
        std::cerr << "slug 仅允许小写字母、数字与连字符。\n";
        std::cout << "例如：my-first-post-2000-01-01\n";
        return 1;
    }

    namespace fs = std::filesystem;
    const fs::path posts_dir = repo_root / "docs" / "posts";
    std::error_code ec;
    fs::create_directories(posts_dir, ec);  // 没有 posts 目录则创建
    if (ec) {
        std::cerr << "无法创建目录: " << posts_dir.string() << " — " << ec.message() << '\n';
        return 1;
    }

    const fs::path md_path = posts_dir / (std::string(slug) + ".md");
    if (fs::exists(md_path)) {
        std::cerr << "文件已存在: " << md_path.string() << '\n';
        return 1;
    }

    const std::string title = slug_to_title(slug);
    const std::string date = format_date_iso();

    std::ofstream out(md_path);
    if (!out) {
        std::cerr << "无法创建文件: " << md_path.string() << '\n';
        return 1;
    }

    // YAML front matter：MkDocs/Material 常用；下面是正文占位
    out << "---\n";
    out << "title: " << title << '\n';
    out << "date: " << date << '\n';
    out << "---\n\n";
    out << "# " << title << "\n\n";

    std::cout << "已创建 " << md_path.string() << '\n';
    std::cout << "请在 mkdocs.yml 的 nav 中为该文章增加一项。\n";
    return 0;
}
