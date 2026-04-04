# 本目录：可执行程序 studylog（多 .cpp 一起编译成一个目标）

add_executable(
  studylog
  main.cpp      # 入口：解析 argv、分发子命令
  cli.cpp       # 打印帮助文案
  paths.cpp     # 查找仓库根目录
  cmd_log.cpp   # 子命令 log
  cmd_blog.cpp  # 子命令 blog
  cmd_todo.cpp  # 子命令 todo
)

# GCC 下 std::filesystem 有时需要显式链接 libstdc++fs；Clang/MSVC 通常不需要
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
  target_link_libraries(studylog PRIVATE stdc++fs)
endif()
