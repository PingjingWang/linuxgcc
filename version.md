version 0.0.1
#1.当前仓库初始化为git仓库

git init
假设团队合作，你的角色是主线则：git config --global init.defaultBranch main
或者你需要切换分支作为团队的其它参与者：
git branch feature-xyz          # 创建分支
git checkout feature-xyz        # 切换到该分支
git checkout -b feature-xyz     # 创建并切换
git merge feature-xyz           # 将 feature-xyz 合并到当前分支
git branch -d feature-xyz       # 删除分支（已合并）

#2.配置身份信息

git config user.name "你的GitHub用户名"
git config user.email "你的GitHub注册邮箱"

#添加文件到暂存区并完成第一次提交

##3.1查看当前仓库状态

git status

##3.1添加文件到暂存区

git add .（可选文件）

##3.2提交给git版本

git commit -m "first commit: 初始化笔记仓库"

#version 0.0.2
#4.搭建仓库结构
-	搭建基本项目目录和结构，在根目录中编辑CMake.txt文件初始化及包含子目录
-	子目录-app/studylog 下CMake.txt则添加main.cpp即可，下一步则是验证编译能否成功即运行main.cpp

-	在仓库根目录执行这些命令：
```bash
	
cmake -S . -B build
cmake --build build
./build/app/studylog/studylog
```
