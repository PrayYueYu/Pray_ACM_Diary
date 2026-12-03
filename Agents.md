# Agents.md — 仓库协作规则（对 AI 编码代理强制生效）

> 本文件约束所有在本仓库工作的自动化代理（Claude Code、Codex、Cursor、Copilot Agent、以及各类 IDE 的 agent 模式）。
> 违反下面规则的代价不是"风格问题"，而是仓库所有者**真实的数据丢失**——2026-12-04 已经发生过一次。

---

## 0. 最重要的一条：禁止擅自创建分支

**绝对不允许擅自创建新的 branch，本地和远端都不行。**

明确禁止：

- `git branch <新名字>`
- `git checkout -b` / `git switch -c`
- `git worktree add`（变相的新分支工作区）
- `git push origin <新分支名>`
- 在 GitHub Desktop、VS Code、IDEA 等图形界面里点"New Branch"

如果任务看起来"需要一个分支来做"，**请停下来**，向仓库所有者说明理由，等他明确同意。没有明确同意就不做。

本仓库只允许存在 `main` 一个分支，上游是 `origin/main`。

---

## 1. 禁止擅自改变工作区状态

以下命令在未获明确许可时一律禁止执行：

| 命令 | 为什么危险 |
| --- | --- |
| `git checkout <branch>` / `git switch <branch>` | 切换分支会覆盖/删除工作区里未提交的新文件 |
| `git reset --hard` / `git reset --keep` | 会连带删除已 `git add` 但未提交的新文件 |
| `git clean -fd` / `git clean -fdx` | 直接删除未跟踪文件（通常就是用户刚写的代码） |
| `git stash` / `git stash push -u` / `git stash drop` / `git stash clear` | 会把用户的工作"藏起来"，极易造成"文件凭空消失" |
| `git rm` / 删除任何已有文件 | 破坏用户资料 |
| `git push --force` / `--force-with-lease` / 任何改写已推送历史的操作 | 影响远端仓库 |

**GitHub Desktop 的"切换分支"会自动 stash 未提交的改动**，看上去就像文件全部消失。不要用图形界面切分支。

---

## 2. 允许做的事

只读检查（安全，鼓励先做）：

```
git status            git log --oneline --graph --all --decorate
git diff              git show <commit>
git branch -a -vv     git reflog          git stash list
git ls-remote origin  git fsck --lost-found
git cat-file -p <obj> git rev-parse <ref>
```

- 新建、修改、删除**本任务范围内**的源码/文档文件（日常工作）。
- `git add` / `git commit`：**仅当任务明确要求提交时**。提交前必须先 `git status` 逐条确认。
- `git push` 到 `main`：**仅当任务明确要求推送时**。

---

## 3. 提交纪律

1. 提交前必须运行 `git status`，逐条确认改动文件都在本次任务范围内。
2. 不要把构建产物和临时文件提交进仓库：`*.exe`、`.cph/`、`*.prob`、`*.out`、`*.zip`。
3. 大的二进制文件（`.pdf`、`.docx`、图片、数据集）不要提交，除非任务明确要求。
4. 提交信息必须说明做了什么。**禁止** `111`、`update`、`fix`、`.` 这类无意义信息。
5. 一次提交只做一件事；不要把一个任务的历史合并成一个大提交。

---

## 4. 不确定时该怎么做

遇到看不懂的 git 状态时（游离 HEAD、存在未合并分支、有 stash、有冲突、文件"莫名消失"）：

1. **只做只读检查**，如实报告现状（有哪些分支、reflog 发生过什么、stash 里有什么）；
2. **不要**为了"把状态弄干净"而执行任何会改变状态的命令；
3. 把选择权交回给仓库所有者，等指令。

宁可多问一句，也不要做不可逆的操作。

---

## 5. 本仓库背景

- 这是一个个人的 **ACM 学习记录 / 出题资料** 仓库，内容几乎全部是多年手工积累。
- 唯一的远程备份是 GitHub 上的 `origin/main`，**它无法替代本地内容**：本地未提交的新文件一旦被覆盖就真的没了。
- `出题/` 存放出题相关资料；当前工作区的 `.gitignore` 已加入 `/出题/`。
- 目录结构：`!各类算法/`（算法笔记）、`!题目合集（包括做题记录）/`（按平台分类的题解代码）、`出题/`（命题资料）。

---

## 6. 事故记录（为什么有这份文件）

2026-12-04 01:12，一个自动化代理在仓库里新建了 `codex/tears-of-time` 分支。随后在 GitHub Desktop 里切回 `main` 时，未提交的 23 个新文件（2026CCPC 厦门 / 女生赛、2026ICPC 沈阳、2026辽宁省赛 的代码与题解）连同 `!各类算法/ACM算法大全.md` 的修改一起从工作区消失，只能靠 GitHub Desktop 自动留下的 stash（`9cc1eda`）才救回来。

由此确立本文件的规则：**不建分支、不切分支、不动 stash、不做不可逆操作。**
