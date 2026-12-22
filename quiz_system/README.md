# 环保知识问答竞赛系统

> 大学二年级课程设计 · 纯 C 控制台版（V1）+ easyX 图形界面版（V2）

## 项目简介

以「环保知识」为主题的问答竞赛系统。数据全部用**结构体 + 指针单链表**在内存中组织，
用**固定宽度文本文件**持久化，不依赖数据库。

- **V1 Console 版**：纯 C（C11）、`gcc` 编译、控制台菜单。集中模型 `QuizSystem` +
  M1~M11 共 11 个模块 / 89 个函数；`quiz_single.c` 是内置 30 题、可直接运行的完整版本。
- **V2 UI 版**：`quiz_ui.cpp` + `ui_easyx.cpp`，用 easyX 绘制窗口与两列 10 个菜单按钮，
  业务层与 V1 完全一致（`#define printf ui_text_line` 把输出导入图形窗口），
  按 `给CodeBuddy的GUI开发指令.md` 逐步填充界面细节。

## 快速开始

```bat
:: V1 骨架（10 项菜单，功能为 TODO 桩）
build.bat
:: 可直接运行的完整控制台版
gcc -std=c11 quiz_single.c -o quiz_single.exe && quiz_single.exe
:: V2 图形界面版（需先安装 EasyX for MinGW）
check_easyx.bat && build_easyx.bat && 启动UI答题系统.bat
```

`questions.txt` 是随仓库提供的示例题库（30 题，固定宽度）；`accounts.txt` /
`scores.txt` / `details.txt` 由程序运行时生成，不入库。

详细文件说明、模块划分、编译方式与 CodeBuddy 开发指令见下方第 1~9 节。

---

# Environmental Knowledge Quiz - Code Skeleton

Pure C / console / singly linked lists / fixed-width text files.
Skeleton style: one central `QuizSystem` model, `app_*` entry functions,
English `Module Mx:` comments, `TODO: impl...` stubs.

> **V2.0 UI 升级（重要，先读第 9 节）**：本目录已在**原地**升级出 easyX 图形界面版骨架
> （`ui_easyx.h` / `ui_easyx.cpp` / `quiz_ui.cpp`），下面第 1~8 节描述的是
> **V1 Console 版基线**，文件全部保留，仍可用 `build.bat` 编译。
> UI 版的编译命令、环境安装、给 CodeBuddy 的填充指令见 **第 9 节**。
> V1 全部文档的完整归档不含在本仓库内（课程设计文档单独交付）。

## 1. What this skeleton is

A **compilable, runnable** C project frame. Open it in CodeBuddy / VS Code:

- `common.h` - macros, entity structs, and the central `QuizSystem` model
- `model.c` - `model_init()` / `model_free()` for the whole model
- `main.c` - `app_show_menu` / `app_dispatch` / `app_run` / `main`
- `ui.c` - ready-to-use menu and safe input helpers (read int / string / A-D / pause)
- 8 business modules - full function signatures, bodies are `/* TODO: ... */` stubs

Run it now: the 10-item menu shows and `10` quits. Every real feature is a TODO for you to fill.

## 2. File map (Module numbers)

| Module | Files | Responsibility | Status |
|---|---|---|---|
| M1 | `common.h` / `common.c` | macros, structs, shared helpers | header done, helpers TODO |
| M2 | `model.h` / `model.c` | init / free the whole model | TODO |
| M3 | `account.h` / `account.c` | register, login, logout, password, permission | TODO |
| M4 | `question.h` / `question.c` | question CRUD + admin-guarded entry | TODO |
| M5 | `quiz.h` / `quiz.c` | draw / answer / score / publish / save | TODO |
| M6 | `competition.h` / `competition.c` | login guard + competition entry | TODO |
| M7 | `score.h` / `score.c` | score save, query, rank by source | TODO |
| M8 | `detail.h` / `detail.c` | detail save, query, wrong-answer review | TODO |
| M9 | `main.h` / `main.c` | menu / dispatch / run loop / main | run loop done, dispatch TODO |
| M10 | `storage.h` / `storage.c` | read / write four fixed-width files | TODO |
| M11 | `ui.h` / `ui.c` | menu + safe input helpers | done |

Build files: `build.bat` (Windows), `build.sh` (Linux/macOS), `Makefile`, `.vscode/tasks.json` (Ctrl+Shift+B).

## 3. Key design: central model

Unlike a pile of global variables, all state lives in one `QuizSystem` object
created on the stack in `main` and passed by pointer into every module:

```c
QuizSystem sys;
model_init(&sys);
app_run(&sys);
```

Every business function takes `QuizSystem *sys` as a parameter and accesses
`sys->questionHead`, `sys->scoreCount`, `sys->loggedInRole`, etc.

## 4. Build & run

Windows: double-click `build.bat`, then run `quiz.exe`.
Linux/macOS: `bash build.sh`, then `./quiz`.
CodeBuddy: press `Ctrl+Shift+B` to run the default build task.

First run prints "file not found" hints (normal). Four `.txt` files are written on exit.

## 5. Fill order in CodeBuddy

Implement one module at a time, compile after each:

1. `common.c` - string copy + newline trim
2. `model.c` - init / free
3. `account.c` - memory ops first, then password & permission
4. `question.c` - CRUD, then `question_management_ui` with admin guard
5. `storage.c` - fixed-width read/write
6. `quiz.c` - draw / answer / score / publish / save
7. `competition.c` - login guard + entry
8. `score.c` / `detail.c` - boards, ranking, details, wrong-answer review
9. `main.c` - fill `app_dispatch` (menu numbers 1-9)

Example prompt for CodeBuddy:
> Implement `account_create` in account.c: malloc an Account node, copy fields
> with common_str_copy, set role, next = NULL, return NULL on malloc failure.
> Use standard C only.

## 6. Conventions (must follow)

1. Standard C only: `.c` files, `gcc`, no C++ syntax or STL.
2. String fields: after `strncpy`, always write `'\0'` at the end.
3. State chars: role `'A'` admin / `'U'` user; source `'P'` practice / `'C'` competition;
   correctness `'Y'` / `'N'`; answer `'A'`..`'D'`.
4. Fixed-width files: write with `%-20s` style widths, read with `fgets` + `strncpy` by offset.
5. UTF-8: one Chinese char is ~3 bytes; widths are in bytes.
6. Input safety: always `fgets` then parse, never `scanf` directly.
7. Permission: question management must go through `admin_require_admin(sys)`.
8. Ranking: split by source; ties share a rank (1,1,3).
9. Login state lives in memory only; re-login is required after restart.

## 7. Built-in administrator

- username: `admin`  password: `admin123`
- created by `account_ensure_admin()` at startup, not by registration.
- changed passwords are saved to `accounts.txt`.

## 8. Data files

| File | Content | Fields per line |
|---|---|---|
| `accounts.txt` | accounts | username / password / name / class / student id / role |
| `questions.txt` | question bank | id / content / A / B / C / D / answer / category / difficulty / explanation |
| `scores.txt` | scores | id / name / source / total / correct / score / time |
| `details.txt` | details | id / score id / question id / content / your answer / correct answer / isCorrect / score |

Question content is chosen from public sources and entered manually; no built-in questions.

---

## 9. V2.0 UI edition (easyX) - hand the coding to CodeBuddy

### 9.1 What changed (and what did NOT)

The V1 console version was **upgraded in place**; no old file was deleted.

| Item | V1 Console | V2.0 UI |
|---|---|---|
| Interface | console menu + `printf` | easyX window + 10 buttons + `InputBox` |
| UI layer | `ui.c` | `ui_easyx.h` / `ui_easyx.cpp` (skeleton) |
| Entry | `quiz_single.c` (full C impl) | `quiz_ui.cpp` (same code + UI wrappers) |
| Compiler | `gcc` / `.c` | `g++` / `.cpp` / `-leasyxw` |
| 30 FR / 14 NFR / 4 data files / 30 built-in questions / `admin` `admin123` | same | **unchanged** |

**The trick that keeps it simple**: `quiz_ui.cpp` keeps the six V1 `ui_*`
function names as thin wrappers, and `#define printf ui_text_line` redirects
every business `printf` into the EasyX window. So the 1400+ lines of account /
question / quiz / score / detail / storage logic are **byte-for-byte identical**
to `quiz_single.c`. CodeBuddy should work on `ui_easyx.cpp`, not on the business code.

### 9.2 New files

| File | Purpose |
|---|---|
| `ui_easyx.h` | UI layer API (window, buttons, mouse loop, text screen, input) |
| `ui_easyx.cpp` | UI layer skeleton - minimal working implementation + `TODO` marks |
| `quiz_ui.cpp` | UI entry: V1 business code + 6 UI wrappers + `app_run` / `main` |
| `build_easyx.bat` | compile UI edition |
| `check_easyx.bat` | environment self-check: g++ / headers / lib / syntax |
| `启动UI答题系统.bat` | build-if-needed and launch |
| `.vscode/tasks.json` | `Ctrl+Shift+B` now builds the UI edition; V1 gcc task still available |

### 9.3 Install EasyX for MinGW (required once)

This machine has `g++ 13.2.0`, target `x86_64-w64-mingw32`, thread model `win32`,
**msvcrt** runtime, at `D:\soft\mingw64\mingw64`. EasyX is **not installed yet**.

Verified compiler paths (`g++ -E -Wp,-v -` / `g++ -print-search-dirs`):

| What | Real path |
|---|---|
| g++ | `D:\soft\mingw64\mingw64\bin\g++.exe` |
| include (searched) | `D:\soft\mingw64\mingw64\x86_64-w64-mingw32\include` |
| lib (searched) | `D:\soft\mingw64\mingw64\x86_64-w64-mingw32\lib` and `D:\soft\mingw64\mingw64\lib` |

> Note: `D:\soft\mingw64\mingw64\include` exists but is **NOT** in g++'s
> `<...>` search path. Put the headers in the `x86_64-w64-mingw32\include` folder,
> otherwise `check_easyx.bat` step 2 will still report "graphics.h not found".

**Option A - installer (auto)**: download `EasyX_26.10.25` from https://easyx.cn
and run it. The row "EasyX 文档 / 桌面路径" only creates a desktop shortcut for
the online manual - it does not install the library. Find the **MinGW / MinGW-w64**
row and click "选择安装目录", then choose the compiler root
`D:\soft\mingw64\mingw64`. VS rows showing "(未检测到)" can be ignored.

**Option B - manual (recommended, path is unambiguous)**: the installer is a
7-Zip self-extracting archive, so rename the `.exe` to `.7z` and extract it,
or download `easyx4mingw_25.9.10.zip` from https://go.easyx.cn/easyx4mingw.
Then copy:

| From | To |
|---|---|
| `include\easyx.h`, `include\graphics.h` | `D:\soft\mingw64\mingw64\x86_64-w64-mingw32\include` |
| `lib_mingw_msvcrt\x64\libeasyxw.a` (and `libeasyx.a`), or `lib64\libeasyxw.a` | `D:\soft\mingw64\mingw64\x86_64-w64-mingw32\lib` |

`lib_mingw_msvcrt/x64` is the exact match for this `x86_64-win32-seh-msvcrt`
compiler. Use `lib_mingw_ucrt/x64` only if you switch to a UCRT compiler.
File list reference: https://docs.easyx.cn/en-us/manual-setup

Then:
1. Run `check_easyx.bat`. It verifies g++, `graphics.h`, `-leasyxw` linking
   (with a minimal `initgraph`/`circle` program) and the skeleton's syntax.
2. Run `build_easyx.bat`, then `启动UI答题系统.bat`.

> Why Unicode (`-leasyxw`)? Source and data files are UTF-8, while EasyX MBCS
> drawing uses the system ANSI code page. `ui_widen()` in `ui_easyx.cpp`
> converts UTF-8 to `wchar_t*` with `MultiByteToWideChar(CP_UTF8, ...)`,
> so Chinese text and `questions.txt` stay correct without changing file format.

### 9.4 Build command

```
g++ -std=c++11 -Wall -Wextra -O2 -o quiz_ui.exe quiz_ui.cpp ui_easyx.cpp -leasyxw -lgdi32 -lole32 -loleaut32 -luuid -limm32 -lmsimg32
```

In CodeBuddy: `Ctrl+Shift+B`. Encoding must be UTF-8.

### 9.5 What to ask CodeBuddy (fill order)

> Ready-to-copy Chinese prompts (5 rounds, with contracts, build commands and
> acceptance checks): `给CodeBuddy的GUI开发指令.md` in this folder.

The UI layer is a **skeleton**: the window, buttons, mouse loop, text output and
`InputBox` inputs already work, but the presentation is minimal. Suggested prompts:

1. "In `ui_easyx.cpp`, implement paging/scrolling in `ui_text_line` and
   `ui_text_end` so long question lists, results and detail lists are readable."
2. "Implement a real masked password input in `ui_input_password` using a
   self-drawn box and `WM_CHAR`, showing `*` instead of the real character."
3. "Add confirmation dialogs (delete question, clear scores) and nicer button
   hover/active states using `ExMessage` and `ui_draw_button`."
4. "Wrap long Chinese lines in `ui_text_line` so they fit `UI_WIN_W`."
5. "Verify all 30 acceptance criteria in
   `../环保知识问答竞赛_需求分析报告.md` section 8 against the UI version."

Keep the six `ui_*` wrapper signatures in `quiz_ui.cpp` unchanged - that is the
contract with the business layer.

### 9.6 Rollback

If the teacher requires pure C / console, use the V1 baseline:
`build.bat` + `quiz.exe` (or `启动答题系统.bat`), or copy back everything from
`../archive/console_v1/`. The four `.txt` data files are shared and compatible.
