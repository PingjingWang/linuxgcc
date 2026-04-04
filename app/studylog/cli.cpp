#include "cli.hpp"

#include <iostream>

// 把完整用法打到终端；内容与 README / 子命令行为保持一致，方便新手复制示例
void print_usage() {
    std::cout << R"(studylog — 学习仓库笔记与博客草稿 CLI

用法:
  studylog [help|-h|--help]
  studylog log add <消息...>
  studylog blog new <slug>
  studylog todo add <任务...>
  studylog todo list
  studylog todo done <序号>

子命令:
  help, -h, --help    显示本说明
  log add             追加一行到 logs/studylog-cli.md（带时间戳）
  blog new            在 docs/posts/<slug>.md 创建草稿（需小写字母、数字、连字符）
  todo add/list/done  管理 data/todos.txt 中的待办

新建文章后请在 mkdocs.yml 的 nav 里为 docs/posts/<slug>.md 增加一项。
)";
}
