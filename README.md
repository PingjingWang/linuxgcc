# linuxgcc

Linux shell + C++ 学习仓库：把命令、语法、CMake、Shell 脚本和学习过程整理成 **Markdown**，用 **MkDocs** 生成可回看的静态站点。

## 当前目标

- 熟悉常用 Linux shell 与脚本自动化
- 掌握 C++ 基础与命令行程序结构（`argc`/`argv`、多文件工程）
- 会用 Git、CMake 组织小项目
- 用阶段文档（`docs/phase-*.md`）和站点复盘学习路径

## 仓库里有什么

| 路径 | 说明 |
|------|------|
| `app/studylog/` | C++ 命令行工具 **studylog** 源码（`main` + 各子命令 `.cpp`） |
| `scripts/` | `build.sh`：CMake 配置与编译；`dev.sh`：编译后启动文档本地预览 |
| `docs/` | MkDocs 站点内容与阶段说明；`docs/posts/` 存放 `blog new` 生成的文章草稿 |
| `logs/` | 学习日志；`studylog log add` 默认追加到 `logs/studylog-cli.md` |
| `data/` | `studylog todo` 使用的 `todos.txt`（首次运行自动创建目录） |
| `notes/` | 零散笔记（可选） |
| `mkdocs.yml` | 站点导航与主题配置 |
| `version.md` | Git / CMake 等操作备忘（个人笔记） |

## 环境要求

- **CMake** ≥ 3.16  
- **C++17** 编译器（GCC 推荐；GCC 下工程已按需链接 `stdc++fs`）  
- 使用 **`scripts/dev.sh`** 或自行预览文档时：安装 **MkDocs** 与 **Material** 主题（与 `mkdocs.yml` 一致）

## 构建 studylog

在仓库**根目录**（或任意子目录，程序会向上查找含 `CMakeLists.txt` 与 `docs/` 的根）：

```bash
cmake -S . -B build
cmake --build build
```

也可执行（需可执行权限：`chmod +x scripts/build.sh`）：

```bash
./scripts/build.sh
```

可执行文件路径：`build/app/studylog/studylog`。

## studylog 用法

程序通过**子命令**工作；无参数或 `help` / `-h` / `--help` 会打印完整说明。

| 命令 | 作用 |
|------|------|
| `studylog log add <消息...>` | 向 `logs/studylog-cli.md` **追加**一行（带本地时间戳） |
| `studylog blog new <slug>` | 在 `docs/posts/<slug>.md` 新建草稿（YAML front matter + 标题）；**slug** 仅小写字母、数字、连字符 |
| `studylog todo add <任务...>` | 在 `data/todos.txt` 末尾追加一条待办 |
| `studylog todo list` | 列出待办（带序号） |
| `studylog todo done <序号>` | 按序号删除一条待办 |

**博客草稿与站点**：新建 `docs/posts/xxx.md` 后，需在 **`mkdocs.yml` 的 `nav` →「文章」**下手动增加对应条目，否则侧栏可能看不到该页。说明见 `docs/posts/index.md`。

示例：

```bash
./build/app/studylog/studylog help
./build/app/studylog/studylog log add "今天学了 CMake add_subdirectory"
./build/app/studylog/studylog blog new my-first-post
./build/app/studylog/studylog todo add "读完 phase-2 文档"
```

源码内有关键中文注释，便于对照学习。

## 文档站点（MkDocs）

```bash
mkdocs serve
```

或使用（先编译再开服务）：

```bash
./scripts/dev.sh
```

浏览器访问终端提示的本地地址（多为 `http://127.0.0.1:8000`）。

## 学习路线（与 `docs/` 对应）

1. 环境与仓库骨架 — `docs/phase-1-environment.md`  
2. C++ 基础与 CLI — `docs/phase-2-cpp-basics.md`  
3. Shell 自动化 — `docs/phase-3-shell-automation.md`  
4. 博客化整理与回顾 — `docs/phase-4-review-and-publish.md`  

总览见 `docs/roadmap.md`。
