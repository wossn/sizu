# 给 CodeBuddy 的 GUI 开发指令（可直接复制）

> 项目目录：`C:\Users\你可能\WorkBuddy\2026-12-21-15-07-28\quiz_system`
> 当前状态：easyX 已安装、`quiz_ui.cpp` + `ui_easyx.cpp` 已能编译链接生成 `quiz_ui.exe`（g++ 13.2.0 / MinGW-w64，Unicode 版 `-leasyxw`）。
> 目标：**只改 `ui_easyx.cpp`**（必要时可改 `ui_easyx.h` 的常量），把界面层骨架补成完整 GUI；业务代码一行都不用写。

---

## 一、骨架文件清单（先读这几个）

| 文件 | 状态 | 说明 |
|---|---|---|
| `ui_easyx.h` | 接口已定 | 窗口尺寸常量 + 所有 `ui_*` 函数声明；**函数签名不要改** |
| `ui_easyx.cpp` | **骨架，待填充** | 唯一需要写的文件。窗口、两列 10 个按钮、鼠标消息循环、`InputBox` 输入、文字输出已能跑，但表现很简陋，文件里有 4 处 `TODO` |
| `quiz_ui.cpp` | 完整，勿改业务层 | 由 V1 的 `quiz_single.c` 复制而来，只改了 133 行：6 个 `ui_*` 薄包装 + `#define printf ui_text_line` + UI 输入 + `app_run/main`。1400+ 行业务逻辑与 V1 逐字节一致 |
| `build_easyx.bat` / `check_easyx.bat` | 已可用 | 编译 / 环境自检 |
| `../环保知识问答竞赛_需求分析报告.md` | 验收依据 | 第 8 节 AC-01~AC-30；FR-30 项、NFR-14 项 |

编译命令（等价 `build_easyx.bat`，Ctrl+Shift+B）：

```
g++ -std=c++11 -Wall -Wextra -O2 -o quiz_ui.exe quiz_ui.cpp ui_easyx.cpp -leasyxw -lgdi32 -lole32 -loleaut32 -luuid -limm32 -lmsimg32
```

## 二、必须遵守的契约（写在每条提示词里）

1. **不要修改 `quiz_ui.cpp` 中 6 个 `ui_*` 包装函数的签名**（`ui_show_main_menu`、`ui_read_int`、`ui_read_string`、`ui_read_choice_abcd`、`ui_print_header`、`ui_pause`），它们是业务层与界面层的唯一接口。
2. **不要改动业务层**：`quiz_ui.cpp` 里账户 / 题库 / 答题 / 竞赛 / 成绩 / 明细 / 存储的代码、`#define printf ui_text_line` 映射、内置 30 题数据，全部保持不变。
3. 源码与 `*.txt` 数据文件都是 **UTF-8**；EasyX 用宽字符绘制，`ui_widen()` 已做 UTF-8→`wchar_t*` 转换，不要改成 MBCS 或 `-leasyx`。
4. 输出仍走 `ui_text_begin` / `ui_text_line` / `ui_text_end`，输入仍走 `ui_input_*`；可新增静态辅助函数，但不要新增新的全局入口。
5. 每轮改完必须编译通过并实际运行点一遍相关菜单，再进入下一轮。

## 三、可直接复制的提示词（按顺序发给 CodeBuddy，一轮一条）

**第 1 轮 · 分页/滚动（最优先）**

```
只修改 ui_easyx.cpp（不要动 quiz_ui.cpp 的业务层和 6 个 ui_* 包装签名）。
当前 ui_text_line 在 g_lineCount 达到 UI_MAX_LINES(20) 后直接丢弃后续行，
ui_text_end 只是画一个「返回」按钮，导致题库列表、成绩榜、答题明细等长输出
看不到后面的内容。请实现：
1) 把 ui_text_begin / ui_text_line / ui_text_end 改成"先缓存到动态/静态行数组、
   在 ui_text_end 里统一绘制"的分页显示，每页按 UI_WIN_H 计算可容纳行数；
2) 增加「上一页 / 下一页 / 返回」三个按钮，用 ExMessage 鼠标消息循环翻页，
   并在角落显示"第 x / y 页"；
3) ui_text_line 里保留现有的 vsnprintf 格式化与去尾换行逻辑，
   printf 映射和 UTF-8 -> wchar_t 的 ui_widen 不变；
4) 编译并运行，逐项验证菜单 1(题库列表)、7(成绩查询)、8(成绩排名)、9(明细查询)
   的长输出能翻页看到全部内容。
```

**第 2 轮 · 密码掩码输入**

```
只修改 ui_easyx.cpp。EasyX 的 InputBox 没有掩码功能，当前 ui_input_password
直接调用 ui_input_string，密码明文显示。请用自绘输入框替代：
1) 处理 WM_CHAR / EM_CHAR 消息收集字符，退格可删除，回车确认，ESC 取消；
2) 屏幕上只画 '*'，真实内容存到 buf，长度不超过 maxLen；
3) 保持 ui_input_password(char *buf, int maxLen) 签名不变，
   其余 ui_input_* 仍用 InputBox；
4) 编译并运行，验证菜单 3 注册（输两遍密码）、4 登录、5 修改密码
   都显示星号且能正常登录/改密。
```

**第 3 轮 · 确认框与按钮交互**

```
只修改 ui_easyx.cpp。请增加：
1) 通用确认框 ui_confirm(const char *title, const char *msg)，
   画「确定 / 取消」两个按钮并返回 1/0；把它接到删除题目、清空成绩等
   破坏性操作前的提示（可在 ui_easyx.cpp 内提供，由现有 ui_message 调用链触发）；
2) 主界面按钮的 hover / active 视觉状态更明显，点击有短暂按下反馈；
3) 「返回」按钮和翻页按钮统一样式；
4) 编译运行，确认不出现鼠标消息丢失、连点或卡死。
```

**第 4 轮 · 中文长行换行与配色**

```
只修改 ui_easyx.cpp。请实现：
1) ui_text_line 输出前按 UI_WIN_W 做中文长行折行（按显示宽度，
   用 textwidth(ui_widen(...)) 判断，避免把一个汉字拆到两行），
   折行后仍参与第 1 轮的分页；
2) 优化配色、字号、标题栏和按钮圆角/边框，界面像一份课程设计作品；
3) 保持所有函数签名和 UTF-8 编码不变。
```

**第 5 轮 · 验收**

```
对照 ../环保知识问答竞赛_需求分析报告.md 第 8 节 AC-01~AC-30，
逐项在 UI 版上操作验证：注册/登录/改密/权限、题库增删改查（仅 admin）、
固定随机 10 题、每题 10 分、最后统一公布答案与解析、正确率、错题回顾、
练习榜与竞赛榜分开并标注来源、只按姓名查明细、重启后需重新登录、
admin/admin123 内置账号等。列出不通过项并只改 ui_easyx.cpp 修复，
最后用 build_easyx.bat 完整编译一次并确认零错误。
```

## 四、每轮的验证动作

1. `check_easyx.bat` —— 环境自检（g++ / graphics.h / `-leasyxw` 链接 / 语法）。
2. `build_easyx.bat` 或 `Ctrl+Shift+B` —— 编译，必须无错误。
3. 双击 `启动UI答题系统.bat` —— 实际点菜单验证。
4. 注意：`-O2` 下会有 4 条 `strncpy` 的 `-Wstringop-truncation` 警告，来自 `quiz_ui.cpp` 的固定宽度字段拷贝 `cut_field`，是 V1 设计的预期行为，不是错误，不要为此改业务层。

## 五、回退

如果老师要求纯 C 控制台版：`build.bat` + `quiz.exe`，或从 `../archive/console_v1/` 完整拷回；四个 `.txt` 数据文件两版通用。
