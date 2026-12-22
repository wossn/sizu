#define UNICODE
#define _UNICODE

/*
 * Module M10 (UI): EasyX graphical interface layer (skeleton).
 *
 * This file is the ONLY place that talks to EasyX. All six legacy ui_*
 * functions in quiz_ui.cpp are thin wrappers around functions here, so the
 * 1400+ lines of business logic (account / question / quiz / score /
 * detail / storage) are completely unchanged from the V1 console version.
 *
 * TODO for CodeBuddy:
 *   - scrolling / paging in ui_text_end for long question & detail lists;
 *   - real masked password input in ui_input_password;
 *   - hover animation, confirmation dialogs, and per-screen layouts;
 *   - nicer colour scheme and word wrapping for long Chinese lines.
 */

#include "ui_easyx.h"
#include <graphics.h>
#include <conio.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>

/* ---------------- static state ---------------- */
static const char *kMenuText[10] = {
    "题库管理（仅管理员）",
    "开始练习",
    "账户注册",
    "账户登录 / 退出登录",
    "修改密码",
    "开始竞赛（需登录）",
    "成绩查询",
    "成绩排名",
    "明细查询",
    "退出系统"
};

static char  g_lines[UI_MAX_LINES][256];
static int   g_lineCount = 0;
static int   g_cursorY = 0;
static int   g_page = 0;              /* current page (0-based) */
static char  g_title[128] = "";

#define UI_COL2_X    (UI_BTN_X + UI_BTN_W + 40)
#define UI_BACK_X    (UI_WIN_W - 220)
#define UI_BACK_Y    (UI_WIN_H - 66)
#define UI_BACK_W    160
#define UI_BACK_H    44

/* ---------------- encoding ---------------- */
/* Convert a UTF-8 string to a wide string for EasyX text drawing.
 * Returns a static buffer; valid until the next call. */
const wchar_t *ui_widen(const char *utf8)
{
    static wchar_t buf[1024];
    int n;
    if (utf8 == NULL) { buf[0] = L'\0'; return buf; }
    n = (int)MultiByteToWideChar(CP_UTF8, 0, utf8, -1, NULL, 0);
    if (n <= 0 || n > 1024) { buf[0] = L'\0'; return buf; }
    MultiByteToWideChar(CP_UTF8, 0, utf8, -1, buf, n);
    return buf;
}

static void wide_from_utf8(wchar_t *dst, int dstCount, const char *src)
{
    if (src == NULL) { dst[0] = L'\0'; return; }
    MultiByteToWideChar(CP_UTF8, 0, src, -1, dst, dstCount);
    dst[dstCount - 1] = L'\0';
}

static void utf8_from_wide(char *dst, int dstCount, const wchar_t *src)
{
    if (src == NULL) { dst[0] = '\0'; return; }
    WideCharToMultiByte(CP_UTF8, 0, src, -1, dst, dstCount, NULL, NULL);
    dst[dstCount - 1] = '\0';
}

/* ---------------- window ---------------- */
void ui_init_window(void)
{
    initgraph(UI_WIN_W, UI_WIN_H);
    setbkcolor(WHITE);
    cleardevice();
    setbkmode(TRANSPARENT);
    setlinecolor(RGB(40, 110, 70));
    settextcolor(BLACK);
    settextstyle(20, 0, L"微软雅黑");
}

void ui_close_window(void)
{
    closegraph();
}

void ui_clear_screen(void)
{
    setbkcolor(WHITE);
    cleardevice();
    setfillcolor(WHITE);
}

void ui_draw_title(const char *title)
{
    settextcolor(RGB(20, 90, 50));
    settextstyle(30, 0, L"微软雅黑");
    outtextxy(60, 34, ui_widen(title));
    setlinecolor(RGB(40, 110, 70));
    line(60, 86, UI_WIN_W - 60, 86);
    settextcolor(BLACK);
    settextstyle(20, 0, L"微软雅黑");
}

void ui_draw_button(int x, int y, int w, int h, const char *text, int hovered)
{
    const wchar_t *wtxt;
    int tw, th;
    setfillcolor(hovered ? RGB(46, 139, 87) : RGB(226, 239, 229));
    setlinecolor(RGB(40, 110, 70));
    fillrectangle(x, y, x + w, y + h);
    rectangle(x, y, x + w, y + h);
    wtxt = ui_widen(text);
    tw = textwidth(wtxt);
    th = textheight(wtxt);
    settextcolor(hovered ? WHITE : RGB(20, 70, 40));
    outtextxy(x + (w - tw) / 2, y + (h - th) / 2, wtxt);
    settextcolor(BLACK);
}

int ui_hit_button(int px, int py, int x, int y, int w, int h)
{
    return (px >= x && px <= x + w && py >= y && py <= y + h);
}

/* Two-column layout: left = 1..5, right = 6..10 */
int ui_menu_index_at(int px, int py)
{
    int col, row, i;
    int x;
    if (py < UI_BTN_Y0) return 0;
    row = (py - UI_BTN_Y0) / (UI_BTN_H + UI_BTN_GAP);
    if (row < 0 || row >= 5) return 0;
    x = (px >= UI_COL2_X) ? UI_COL2_X : UI_BTN_X;
    if (px < x || px > x + UI_BTN_W) return 0;
    col = (px >= UI_COL2_X) ? 1 : 0;
    i = col * 5 + row + 1;
    /* reject clicks in the vertical gap between buttons */
    if (py > UI_BTN_Y0 + row * (UI_BTN_H + UI_BTN_GAP) + UI_BTN_H) return 0;
    return i;
}

void ui_draw_main_screen(void)
{
    int i;
    char label[96];
    ui_clear_screen();
    ui_draw_title("环保知识问答竞赛 · 主界面");
    for (i = 0; i < 10; i++) {
        int col = i / 5;
        int row = i % 5;
        int x = (col == 0) ? UI_BTN_X : UI_COL2_X;
        int y = UI_BTN_Y0 + row * (UI_BTN_H + UI_BTN_GAP);
        (void)snprintf(label, sizeof(label), "%2d.  %s", i + 1, kMenuText[i]);
        ui_draw_button(x, y, UI_BTN_W, UI_BTN_H, label, 0);
    }
    settextcolor(RGB(90, 90, 90));
    settextstyle(16, 0, L"微软雅黑");
    outtextxy(60, UI_WIN_H - 40, L"鼠标点击按钮选择功能 · 数据保存在同目录 txt 文件中");
    settextstyle(20, 0, L"微软雅黑");
    settextcolor(BLACK);
}

void ui_draw_back_button(void)
{
    ui_draw_button(UI_BACK_X, UI_BACK_Y, UI_BACK_W, UI_BACK_H, "返回", 0);
}

/* ---------------- message loop ---------------- */
int ui_wait_main_choice(void)
{
    ExMessage msg;
    int hover = -1;
    for (;;) {
        if (peekmessage(&msg, EM_MOUSE)) {
            if (msg.message == WM_LBUTTONDOWN) {
                int idx = ui_menu_index_at(msg.x, msg.y);
                if (idx >= 1) return idx;
            } else if (msg.message == WM_MOUSEMOVE) {
                int idx = ui_menu_index_at(msg.x, msg.y);
                if (idx != hover) {
                    int col, row;
                    char label[96];
                    ui_draw_main_screen();
                    if (idx >= 1) {
                        col = (idx - 1) / 5;
                        row = (idx - 1) % 5;
                        (void)snprintf(label, sizeof(label), "%2d.  %s",
                                       idx, kMenuText[idx - 1]);
                        ui_draw_button(col == 0 ? UI_BTN_X : UI_COL2_X,
                                       UI_BTN_Y0 + row * (UI_BTN_H + UI_BTN_GAP),
                                       UI_BTN_W, UI_BTN_H, label, 1);
                    }
                    hover = idx;
                }
            }
        }
        Sleep(10);
    }
}

void ui_wait_back(void)
{
    ExMessage msg;
    for (;;) {
        if (peekmessage(&msg, EM_MOUSE)) {
            if (msg.message == WM_LBUTTONDOWN &&
                ui_hit_button(msg.x, msg.y, UI_BACK_X, UI_BACK_Y,
                              UI_BACK_W, UI_BACK_H)) {
                return;
            }
        }
        Sleep(10);
    }
}

/* ---------------- text screen ---------------- */
/* Lines are buffered by ui_text_line() and drawn page by page in
 * ui_text_end(), so long Chinese output (10-question results, question
 * bank, score boards, detail lists) is never truncated. */

#define UI_TEXT_X     60
#define UI_TEXT_Y     110
#define UI_PAGER_X    60
#define UI_PAGER_W    150
#define UI_PAGER_H    44

void ui_text_begin(const char *title)
{
    g_lineCount = 0;
    g_page = 0;
    g_cursorY = UI_TEXT_Y;
    (void)snprintf(g_title, sizeof(g_title), "%s", title ? title : "");
}

/* Buffer one line (printf -> ui_text_line). Strip trailing CR/LF. */
void ui_text_line(const char *fmt, ...)
{
    va_list ap;
    char *line;
    int n;
    if (g_lineCount >= UI_MAX_LINES) return;
    line = g_lines[g_lineCount];
    va_start(ap, fmt);
    (void)vsnprintf(line, sizeof(g_lines[0]), fmt, ap);
    va_end(ap);
    n = (int)strlen(line);
    while (n > 0 && (line[n - 1] == '\n' || line[n - 1] == '\r')) {
        line[--n] = '\0';
    }
    g_lineCount++;
}

/* Draw the lines belonging to one page. */
static void ui_draw_text_page(void)
{
    int i;
    int start = g_page * UI_LINES_PER_PAGE;
    int end;

    ui_clear_screen();
    ui_draw_title(g_title);
    settextstyle(18, 0, L"微软雅黑");
    settextcolor(BLACK);
    if (g_lineCount == 0) return;
    end = start + UI_LINES_PER_PAGE;
    if (end > g_lineCount) end = g_lineCount;
    for (i = start; i < end; i++) {
        if (g_lines[i][0] != '\0') {
            outtextxy(UI_TEXT_X, UI_TEXT_Y + (i - start) * UI_LINE_H,
                      ui_widen(g_lines[i]));
        }
    }
}

/* Draw buffered lines with 上一页 / 下一页 / 返回, wait for the user. */
void ui_text_end(void)
{
    int totalPages;
    int pagerY = UI_WIN_H - 66;
    char pageInfo[64];

    if (g_lineCount == 0) totalPages = 1;
    else totalPages = (g_lineCount + UI_LINES_PER_PAGE - 1) / UI_LINES_PER_PAGE;
    if (g_page >= totalPages) g_page = 0;

    for (;;) {
        ExMessage msg;
        ui_draw_text_page();

        /* page indicator */
        (void)snprintf(pageInfo, sizeof(pageInfo), "第 %d / %d 页",
                       g_page + 1, totalPages);
        settextstyle(16, 0, L"微软雅黑");
        settextcolor(RGB(90, 90, 90));
        outtextxy(UI_WIN_W - 300, pagerY + 14, ui_widen(pageInfo));
        settextstyle(20, 0, L"微软雅黑");
        settextcolor(BLACK);

        if (totalPages > 1 && g_page > 0) {
            ui_draw_button(UI_PAGER_X, pagerY, UI_PAGER_W, UI_PAGER_H, "上一页", 0);
        }
        if (totalPages > 1 && g_page < totalPages - 1) {
            ui_draw_button(UI_PAGER_X + UI_PAGER_W + 16, pagerY,
                           UI_PAGER_W, UI_PAGER_H, "下一页", 0);
        }
        ui_draw_back_button();

        if (peekmessage(&msg, EM_MOUSE)) {
            if (msg.message == WM_LBUTTONDOWN) {
                if (totalPages > 1 && g_page > 0 &&
                    ui_hit_button(msg.x, msg.y, UI_PAGER_X, pagerY,
                                  UI_PAGER_W, UI_PAGER_H)) {
                    g_page--;
                    continue;
                }
                if (totalPages > 1 && g_page < totalPages - 1 &&
                    ui_hit_button(msg.x, msg.y, UI_PAGER_X + UI_PAGER_W + 16, pagerY,
                                  UI_PAGER_W, UI_PAGER_H)) {
                    g_page++;
                    continue;
                }
                if (ui_hit_button(msg.x, msg.y, UI_BACK_X, UI_BACK_Y,
                                  UI_BACK_W, UI_BACK_H)) {
                    return;
                }
            }
        }
        Sleep(10);
    }
}

void ui_message(const char *title, const char *msg)
{
    ui_text_begin(title);
    ui_text_line("%s", msg ? msg : "");
    ui_text_end();
}

void ui_pause_screen(void)
{
    ui_text_begin("提示");
    ui_text_line("操作完成，点击「返回」继续。");
    ui_text_end();
}

/* ---------------- InputBox based input ---------------- */
void ui_input_string(const char *prompt, char *buf, int maxLen)
{
    wchar_t wbuf[256];
    wchar_t wprompt[256];
    int cap = (maxLen < 256) ? maxLen : 256;
    wide_from_utf8(wprompt, 256, prompt);
    wbuf[0] = L'\0';
    if (InputBox(wbuf, cap, wprompt, L"请输入", NULL, 460, 180)) {
        utf8_from_wide(buf, maxLen, wbuf);
    } else {
        buf[0] = '\0';
    }
}

int ui_input_int(const char *prompt)
{
    char buf[64];
    char *endp = NULL;
    long v;
    for (;;) {
        ui_input_string(prompt, buf, (int)sizeof(buf));
        if (buf[0] == '\0') return 0;
        v = strtol(buf, &endp, 10);
        if (endp != buf && v >= 0 && v <= 2147483647L) return (int)v;
        ui_message("输入有误", "请输入数字。");
    }
}

/* Self-drawn answer screen.
 * The question was buffered by printf() -> ui_text_line(); draw the current
 * question block on the window and read A/B/C/D from the keyboard, so the
 * question stays visible while answering (no covering InputBox dialog). */
char ui_input_abcd(const char *prompt)
{
    char answer = 0;
    int start = 0;
    int i;
    int y;
    char hint[160];
    const char *ln;

    /* locate the current question: the last buffered line containing "=====" */
    for (i = 0; i < g_lineCount; i++) {
        if (strstr(g_lines[i], "=====") != NULL) start = i;
    }

    for (;;) {
        setbkcolor(WHITE);
        cleardevice();
        setbkmode(TRANSPARENT);

        settextstyle(26, 0, L"微软雅黑");
        settextcolor(RGB(20, 90, 50));
        outtextxy(60, 34, ui_widen(g_title[0] ? g_title : "答题"));
        setlinecolor(RGB(40, 110, 70));
        line(60, 82, UI_WIN_W - 60, 82);

        settextstyle(20, 0, L"微软雅黑");
        settextcolor(BLACK);
        y = 110;
        for (i = start; i < g_lineCount && y < 520; i++) {
            ln = g_lines[i];
            while (*ln == '\n' || *ln == '\r') ln++;
            if (*ln != '\0') outtextxy(60, y, ui_widen(ln));
            y += UI_LINE_H;
        }

        /* answer box */
        setfillcolor(RGB(240, 248, 242));
        setlinecolor(RGB(40, 110, 70));
        fillrectangle(60, 545, UI_WIN_W - 60, 625);
        rectangle(60, 545, UI_WIN_W - 60, 625);
        settextstyle(20, 0, L"微软雅黑");
        settextcolor(RGB(20, 70, 40));
        (void)snprintf(hint, sizeof(hint), "%s   %c",
                       prompt ? prompt : "你的答案 (A/B/C/D)",
                       answer ? answer : '_');
        outtextxy(80, 560, ui_widen(hint));
        settextstyle(15, 0, L"微软雅黑");
        settextcolor(RGB(110, 110, 110));
        outtextxy(80, 592, L"按 A / B / C / D 作答 · 回车确认 · 退格清除 · Esc 取消");

        {
            /* Read the keyboard through EasyX messages: in a graphics window
             * getch() reads the console stdin, not the window, so keys typed
             * by the user never arrive. Use WM_CHAR/WM_KEYDOWN instead. */
            ExMessage msg;
            /* EM_KEY carries WM_KEYDOWN/WM_KEYUP (virtual-key codes). */
            if (peekmessage(&msg, EM_KEY)) {
                if (msg.message == WM_KEYDOWN) {
                    int vk = msg.vkcode;
                    if (vk == VK_BACK) { answer = 0; continue; }
                    if (vk == VK_RETURN || vk == 13) { if (answer) return answer; else continue; }
                    if (vk == VK_ESCAPE) { answer = 0; continue; }
                    /* Letters arrive as uppercase virtual-key codes 0x41..0x44 */
                    vk = toupper(vk);
                    if (vk == 'A' || vk == 'B' || vk == 'C' || vk == 'D') {
                        answer = (char)vk;
                    }
                }
            }
            /* EM_CHAR carries WM_CHAR (typed character, incl. Enter/Backspace/Esc). */
            if (peekmessage(&msg, EM_CHAR)) {
                if (msg.message == WM_CHAR) {
                    int c = (int)msg.ch;
                    if (c == 8) { answer = 0; continue; }
                    if (c == 13) { if (answer) return answer; else continue; }
                    if (c == 27) { answer = 0; continue; }
                    c = toupper(c);
                    if (c == 'A' || c == 'B' || c == 'C' || c == 'D') {
                        answer = (char)c;
                    }
                }
            }
        }
        Sleep(10);
    }
}

/* TODO: EasyX has no masked InputBox. Implement a self-drawn input box
 *       that collects WM_CHAR and draws '*' instead of the real char.
 *       Current skeleton falls back to a plain InputBox. */
void ui_input_password(char *buf, int maxLen)
{
    ui_input_string("请输入密码", buf, maxLen);
}
