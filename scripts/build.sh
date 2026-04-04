#!/usr/bin/env bash
# 作用：在「本仓库根目录」执行 CMake 配置 + 编译，生成 studylog 等可执行文件。
# 用法：在任意目录执行  bash scripts/build.sh  或  ./scripts/build.sh（需 chmod +x）

set -euo pipefail
# -e：任一命令失败则整个脚本退出
# -u：使用未定义变量会报错
# pipefail：管道中任一环节失败也算失败

# 根据「当前脚本文件」的位置算出仓库根目录的绝对路径（不依赖你当前 cd 在哪里）
# BASH_SOURCE[0]：正在运行的这个脚本的路径；dirname：取所在目录 scripts/；/..：上一级即仓库根
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"

# -S .  源码在根目录；-B build  构建输出放到 build/ 目录（生成 Makefile 等）
cmake -S . -B build
# 按 build/ 里的规则真正调用编译器
cmake --build build
