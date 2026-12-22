/* Module M11: ui - console menu and safe input helpers (ready to use).
 * All input goes through fgets to avoid scanf newline issues. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "common.h"
#include "ui.h"

/* Show the main menu (10 items). */
void ui_show_main_menu(void)
{
    printf("\n========================================\n");
    printf("      环保知识问答竞赛  ·  主菜单\n");
    printf("========================================\n");
    printf("  1. 题库管理（仅管理员）\n");
    printf("  2. 开始练习\n");
    printf("  3. 账户注册\n");
    printf("  4. 账户登录 / 退出登录\n");
    printf("  5. 修改密码\n");
    printf("  6. 开始竞赛（需登录）\n");
    printf("  7. 成绩查询\n");
    printf("  8. 成绩排名\n");
    printf("  9. 明细查询\n");
    printf(" 10. 退出系统\n");
    printf("----------------------------------------\n");
}

/* Read an integer, re-prompt on invalid input. */
int ui_read_int(const char *prompt)
{
    char buf[64];
    char *endp = NULL;
    long v;
    for (;;) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            return 0;
        }
        v = strtol(buf, &endp, 10);
        if (endp != buf && v >= 0 && v <= 2147483647L) {
            return (int)v;
        }
        printf("输入有误，请输入数字。\n");
    }
}

/* Read a string and strip the trailing newline. */
void ui_read_string(const char *prompt, char *buf, int maxLen)
{
    int i;
    printf("%s", prompt);
    if (fgets(buf, maxLen, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    i = (int)strlen(buf);
    if (i > 0 && buf[i - 1] == '\n') {
        buf[i - 1] = '\0';
    }
}

/* Read A/B/C/D, upper-case, re-prompt on invalid input. */
char ui_read_choice_abcd(const char *prompt)
{
    char buf[16];
    char c;
    for (;;) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            continue;
        }
        c = (char)toupper((unsigned char)buf[0]);
        if (c == 'A' || c == 'B' || c == 'C' || c == 'D') {
            return c;
        }
        printf("输入有误，请输入 A / B / C / D。\n");
    }
}

/* Print a section title. */
void ui_print_header(const char *title)
{
    printf("\n----- %s -----\n", title);
}

/* Wait for Enter to continue. */
void ui_pause(void)
{
    printf("按回车键继续...");
    (void)getchar();
}
