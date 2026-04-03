# Claude Tutorial

> 这是 `linuxgcc` 项目的持续记录文档。它从零开始，按时间顺序记录每次项目更新、每次提交和每次学习收获。

## 项目目标

- 学习常用 Linux shell 命令
- 学习 C++ 基础语法与工程化
- 学习 Git、CMake、Shell 脚本的配合使用
- 把学习过程整理成可回看的 Markdown 教程

## 学习路线

```mermaid
flowchart TD
    A[阶段 1: 环境与仓库骨架] --> B[阶段 2: C++ 基础与 CLI]
    B --> C[阶段 3: Shell 自动化]
    C --> D[阶段 4: 博客化整理与回顾]
    D --> E[持续复盘与版本发布]
```

## 文档写作规则

每次项目有更新，就在本文档末尾追加一段，固定写这几项：

1. 做了什么
2. 用了什么命令
3. 为什么这么做
4. 遇到了什么问题
5. 怎么解决的
6. 下一步做什么

## 更新日志

### 2026-04-03｜项目启动与文档骨架

#### 做了什么
- 确认了 `linuxgcc` 作为学习仓库的主目录
- 建立了项目骨架和阶段文档
- 规划了 C++ CLI、小脚本、Markdown 教程和静态站点的组合方式
- 明确了“每次更新都写进这份文档”的长期记录方式

#### 用了什么命令
```bash
git status
ls -la
mkdir -p app/studylog scripts docs notes logs
cmake -S . -B build
cmake --build build
```

#### 为什么这么做
- 先搭好骨架，后面每一步都有固定落点
- 先把文档链路建立起来，才能边学边记
- 通过持续追加的单文档方式保留完整学习轨迹

#### 遇到的问题
- 一开始把可执行文件路径理解错了
- 需要区分源码目录和 build 输出目录

#### 怎么解决的
- 明确 `app/studylog/` 是源码目录
- 明确构建后可执行文件会在 `build/app/studylog/studylog`

#### 学到的点
- CMake 子目录结构会影响最终输出路径
- 学习日志写“命令 + 结果 + 原因”最有价值
- 文档最好同时兼顾可读性和可回顾性

#### 下一步做什么
- 补 `app/studylog/main.cpp`
- 补 `app/studylog/CMakeLists.txt`
- 跑通最小可执行程序
- 预览 MkDocs 页面
- 继续追加阶段 1 的学习记录
