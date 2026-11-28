# ☕ C-Daily | Zephyr's C Language Playground

> 记录日常 C 语言学习、数据结构测试与算法练习的代码库。  
> 保持热爱，多敲代码，少爆段错误。

[![C](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![GCC](https://img.shields.io/badge/Compiler-GCC_16.2.0-orange.svg)](https://gcc.gnu.org/)
[![VSCode](https://img.shields.io/badge/IDE-VSCode-blue.svg)](https://code.visualstudio.com/)

## 目录

- [目录](#目录)
- [📚 每日进度 / 实验记录](#-每日进度--实验记录)
- [💡 避坑与备忘录](#-避坑与备忘录)

## 📚 每日进度 / 实验记录

*(以后每天写完代码，就在这里加一行，最新的写在最上面)*

*   **[2026-11-28]** 新增了冒泡排序代码 `src/linked_list.c` `src/helloworld.c`，测试通过。

## 💡 避坑与备忘录

*(这里专门记录你踩过的坑和学到的实用技巧，打勾的表示已解决)*

- [x] **路径不要带空格**：C 语言编译寻址极其敏感，工程路径中绝对不要出现空格。
- [x] **配置 Git Ignore**：`.exe` 编译产物和 `.vscode` 本地配置不应被提交到仓库。
- [x] **Code Runner 报错 WinMain**：是因为代码里缺少 `int main()` 函数。

---
