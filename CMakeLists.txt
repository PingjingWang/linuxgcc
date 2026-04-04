# 仓库顶层 CMake：定义工程名、C++ 标准，并拉入子目录里的目标（如 studylog）

cmake_minimum_required(VERSION 3.16)
project(linuxgcc_study_workflow LANGUAGES CXX)

# 使用 C++17（本项目的 filesystem、chrono 等按 17 编写）
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(app/studylog)
