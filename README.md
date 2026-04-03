# linuxgcc

Linux shell + C++ 学习仓库。这个项目用于边学边记：把命令、语法、脚本、CMake 和阶段复盘都沉淀成可回看的文档。

## 当前目标

- 学习常用 Linux shell 命令
- 掌握 C++ 最基础和常用语法
- 学会 Git、CMake 和 Shell 脚本的配合使用
- 把学习过程整理成 Markdown 博客式文档

## 目录说明

- `app/`：C++ 小程序
- `scripts/`：Shell 脚本
- `docs/`：阶段文档和站点内容
- `notes/`：零散笔记
- `logs/`：学习日志

## 学习路线

1. 环境与仓库骨架
2. C++ 基础与 CLI
3. Shell 自动化
4. 博客化整理与回顾

 ## 构建与运行

 ```bash
 cmake -S . -B build
 cmake --build build
 ./build/app/studylog/studylog
