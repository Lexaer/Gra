# Git 初始化步骤（Windows）

当前环境 `git` 命令不可用，请先安装 Git。

## 1) 安装 Git

优先方式（推荐，管理员 PowerShell）：

```powershell
winget install --id Git.Git -e --source winget --accept-source-agreements --accept-package-agreements
```

安装后**重启终端**，执行：

```powershell
git --version
```

## 2) 在项目目录初始化仓库

```powershell
cd C:\Users\111\Desktop\code
git init
git add .
git commit -m "init: greenhouse web project"
```

> 如果提示未配置用户名邮箱：

```powershell
git config --global user.name "你的名字"
git config --global user.email "你的邮箱"
```

## 3) 关联 GitHub 远程并推送

```powershell
git branch -M main
git remote add origin <你的仓库地址>
git push -u origin main
```

例如：

```powershell
git remote add origin https://github.com/<username>/<repo>.git
```
