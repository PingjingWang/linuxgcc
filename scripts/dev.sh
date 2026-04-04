#!/usr/bin/env bash
# 作用：先编译项目（调用 build.sh），再启动 MkDocs 本地站点，方便边改 docs/ 边在浏览器预览。
# 用法：bash scripts/dev.sh   停止服务：在终端按 Ctrl+C

set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

# 保证 C++ 等已构建；若编译失败，脚本在这里退出，不会执行后面的 mkdocs
"$ROOT/scripts/build.sh"

cd "$ROOT"
# exec：用 mkdocs 进程替换当前 shell 进程，这样 Ctrl+C 直接结束的是 mkdocs
# "$@"：把你在命令行里写在 dev.sh 后面的参数原样传给 mkdocs（如额外端口等）
exec mkdocs serve "$@"
