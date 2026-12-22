#ifndef UI_EASYX_H
#define UI_EASYX_H

/*
 * Module M10 (UI): EasyX graphical interface layer.
 *
 * Design note:
 *   The V1 console skeleton exposed six ui_* functions (ui_show_main_menu,
 *   ui_read_int, ui_read_string, ui_read_choice_abcd, ui_print_header,
 *   ui_pause). quiz_ui.cpp keeps those SIX names as thin wrappers around
 *   this layer, so every business function above the UI layer stays
 *   unchanged. Only this module needs EasyX knowledge.
 *
 *   Encoding: source files and data files are UTF-8, while EasyX text
 *   drawing uses wide strings. ui_widen() converts UTF-8 -> wchar_t*
 *   (MultiByteToWideChar, CP_UTF8). Link with the Unicode EasyX library
 *   (-leasyxw), see build_easyx.bat.
 *
 *   TODO for CodeBuddy: scrolling/paging for long text screens, richer
 *   button states, masked password input, and per-screen layouts.
 */

/* ---- Window geometry ---- */
#define UI_WIN_W      960
#define UI_WIN_H      700
#define UI_BTN_W      380
#define UI_BTN_H      46
#define UI_BTN_X      60
#define UI_BTN_Y0     130
#define UI_BTN_GAP    12
#define UI_LINE_H     26
#define UI_MAX_LINES  400
#define UI_LINES_PER_PAGE 18

/* ---- Window lifecycle (Module M10) ---- */
void ui_init_window(void);
void ui_close_window(void);

/* ---- Drawing helpers ---- */
void ui_clear_screen(void);
void ui_draw_title(const char *title);
void ui_draw_button(int x, int y, int w, int h, const char *text, int hovered);
void ui_draw_main_screen(void);
int  ui_hit_button(int px, int py, int x, int y, int w, int h);
int  ui_menu_index_at(int px, int py);       /* 1..10, 0 = none */
void ui_draw_back_button(void);

/* ---- Mouse message loop ---- */
int  ui_wait_main_choice(void);               /* returns 1..10 */
void ui_wait_back(void);                      /* wait until "Back" is clicked */

/* ---- Text screen: replaces printf-based output ---- */
void ui_text_begin(const char *title);
void ui_text_line(const char *fmt, ...);
void ui_text_end(void);                       /* draw buffered lines + wait back */

/* ---- InputBox based input ---- */
int  ui_input_int(const char *prompt);
void ui_input_string(const char *prompt, char *buf, int maxLen);
char ui_input_abcd(const char *prompt);
void ui_input_password(char *buf, int maxLen);
void ui_message(const char *title, const char *msg);
void ui_pause_screen(void);

/* ---- Internal encoding helper ---- */
const wchar_t *ui_widen(const char *utf8);

#endif /* UI_EASYX_H */
