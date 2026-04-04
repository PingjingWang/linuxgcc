# 首页

欢迎来到 `linuxgcc`。

这是一个面向学习的仓库，用来把 Linux shell、C++、Git、CMake 和 Shell 脚本串成一条可以复盘的学习路径。

## 仓库结构

```text
linuxgcc/
├── app/      # C++ 小程序
├── scripts/  # Shell 脚本
├── docs/     # 阶段文档和站点内容
├── notes/    # 零散笔记
├── demo/     # 单元测试
├── data/     # studylog todo 等本地数据（可选）
└── logs/     # 学习日志
```

长文草稿见导航 **文章**（`docs/posts/`，由 `studylog blog new` 生成）；短记录可用 `studylog log add` 写入 `logs/studylog-cli.md`。

## 学习流程

```mermaid
flowchart TD
    A[学习 Linux shell] --> B[记录到 Markdown]
    B --> C[提交到 Git]
    C --> D[整理成阶段文档]
    D --> E[MkDocs 生成静态站点]
    E --> F[回看与复盘]
    F --> A
```
