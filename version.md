# 此文档记录从项目建立初期开始的操作，方便后续快速查阅

# version v0.1

## 1.当前仓库初始化为git仓库

```bash
git init
#假设团队合作，你的角色是主线则：git config --global init.defaultBranch main
#或者你需要切换分支作为团队的其它参与者：
git branch feature-xyz          # 创建分支
git checkout feature-xyz        # 切换到该分支
git checkout -b feature-xyz     # 创建并切换
git merge feature-xyz           # 将 feature-xyz 合并到当前分支
git branch -d feature-xyz       # 删除分支（已合并）
```

## 2.配置身份信息

```bash
git config user.name "你的GitHub用户名"
git config user.email "你的GitHub注册邮箱"
```

## 3.添加文件到暂存区并完成第一次提交

### 3.1查看当前仓库状态

```bash
git status #可以看修改文件哪些提交哪些还没有
```

### 3.2添加文件到暂存区

```bash
git add .（可选文件） #最好是不要 . 添加所有为文件

#此外还可以在根目录下 .gitignore 文件中写入哪些
#可以忽略的文件，比如构建文件 /build
```

### 3.3提交给git版本

```bash
git commit -m "first commit: 初始化笔记仓库"

```

## 4.搭建仓库结构

- 搭建基本项目目录和结构，在根目录中编辑CMake.txt文件初始化及包含子目录
- 子目录-app/studylog 下CMake.txt则添加main.cpp即可，下一步则是验证编译能否成功即运行main.cpp
- 在仓库根目录执行这些命令：

```bash
	
cmake -S . -B build
cmake --build build
./build/app/studylog/studylog
```

到这里第一步最基本的结构搭建好了,接着上传到远程GitHub仓库

## 5.关联本地仓库与 GitHub 远程仓库

回到你的终端，执行下面命令（将下面的 USER 和 REPO 替换成你的实际内容）：

```bash
git remote add origin https://github.com/你的用户名/你的仓库名.git
```

这条命令告诉本地 Git：“以后我提到 origin 时，就是指这个 GitHub 上的地址”

## 6.推送到 GitHub（上传第一个版本）

由于 GitHub 现在默认的主分支叫 main，而早期 Git 可能叫 master。我们统一用 main。

- 首先确认你本地当前分支名称：

```bash
git branch
```

如果显示 * master，则需要重命名为 main

```bash
git branch -M main
```

- 然后需要将本地文件推送的GitHub

```bash
git push -u origin main
```

-u 表示将本地的 main 分支和远程的 main 分支关联起来，以后只需 git push 即可。
如果是第一次推送，Git 会弹出 GitHub 登录窗口（浏览器或 token），按提示授权即可。

- 如果在这个过程中，设置错了你的网址，会导致关联失败，使用命令修正

```bash
git remote set-url origin https://github.com/用户名/仓库名.git

git remote -v #查看仓库是否设置正确
```

- 如果想让你的项目版本清晰明了，可以打上一个tag注释

```bash
git tag -a v0.1 -m "Release version 0.1
```

- 以后每次你修改或新增笔记，执行：

```bash
git add <file>                 # 添加所有变更
git commit -m "更新说明"   # 提交到本地历史
git push                  # 推送到 GitHub
```

- 以及查看历史版本

```bash
git log --oneline         # 查看所有 commit 列表
git diff 版本号1 版本号2   # 对比两次提交的差异
```

# version v0.2

- 基本实现了 CLI 命令类似功能，具体查阅READ.md
- 可初步调用log blog 命令记录日志和创建一个博客文档
- CMake构建详解

## 1.CMake在单文件以及多文件项目中的常用方法

### 1.1 单文件用法

直接在目录下CMakeLists.txt文件构建

```bash
cmake_minimum_required(VERSION 3.10)   # 指定最低版本
project(MyApp VERSION 1.0)             # 项目名和版本

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加可执行文件

set(SOURCES
    main.cpp
    src/helper.cpp
    src/network.cpp
)
add_executable(my_app ${SOURCES})


```

构建命令：
```bash
mkdir build && cd build #约定俗成单独在build文件中构建项目
cmake ..          # 配置
cmake --build .   # 编译
```


### 1.2大型项目中
典型大型项目目录结构
```text
MyProject/
├── CMakeLists.txt           # 顶层
├── cmake/                   # 自定义 CMake 模块
├── src/
│   ├── CMakeLists.txt       # 主程序
│   └── ...
├── libs/
│   ├── core/
│   │   ├── CMakeLists.txt   # 库 core
│   │   ├── include/
│   │   └── src/
│   ├── network/
│   │   ├── CMakeLists.txt   # 库 network
│   │   └── ...
│   └── utils/
│       ├── CMakeLists.txt
│       └── ...
└── tests/
    ├── CMakeLists.txt
    └── ...
```

- 顶层CMakeLists.txt文件
```bash
cmake_minimum_required(VERSION 3.15) #最低c++版本
project(MyProject VERSION 1.0 LANGUAGES CXX) #项目名称 项目版本 语言

# 全局设置
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # 生成 compile_commands.json 供 IDE 使用

# 添加子目录（顺序很重要：依赖的库要先添加）
add_subdirectory(libs/core)
add_subdirectory(libs/network)
add_subdirectory(libs/utils)
add_subdirectory(src)       # 主程序
add_subdirectory(tests)     # 测试，可选
```

- 子目录的 CMakeLists.txt（以 libs/core 为例）

```bash
# libs/core/CMakeLists.txt
project(core_lib)

# 添加一个静态库
add_library(core STATIC
    src/core_impl.cpp
    src/algorithm.cpp
)

# 指定库的头文件目录（public 表示依赖此库的目标也会自动包含）
target_include_directories(core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

# 可以设置库的编译定义
target_compile_definitions(core PRIVATE CORE_BUILD)

# 链接其他库（如果有依赖）
# target_link_libraries(core PRIVATE another_lib)
```

- 主程序 src/CMakeLists.txt
```bash
# src/CMakeLists.txt
add_executable(my_app main.cpp)

# 链接依赖的库
target_link_libraries(my_app
    PRIVATE
        core          # 库名
        network
        utils
)

# 如果主程序需要额外的头文件目录
target_include_directories(my_app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
```

- 查找并使用第三方库（find_package）

```bash
# 查找 OpenCV
find_package(OpenCV REQUIRED)   # REQUIRED 表示必须找到，否则报错

if(OpenCV_FOUND)
    target_link_libraries(my_app PRIVATE ${OpenCV_LIBS})
    target_include_directories(my_app PRIVATE ${OpenCV_INCLUDE_DIRS})
endif()

# 现代 CMake 的导入目标方式（如果库支持）
find_package(Boost 1.70 REQUIRED COMPONENTS filesystem system)
target_link_libraries(my_app PRIVATE Boost::filesystem Boost::system)
```
- 将需要忽略文件写入 .gitignore中后，就可以执行上传了

```bash
git add .
git commit -m "v0.2 实现了基本cli操作，可新增日志与博客"
git tag -a v0.2 -m "Release version 0.2"
git push origin main

```