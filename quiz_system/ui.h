#ifndef UI_H
#define UI_H

/* Module M11: ui - console menu and safe input helpers (ready to use). */

#include "common.h"

void ui_show_main_menu(void);
int  ui_read_int(const char *prompt);
void ui_read_string(const char *prompt, char *buf, int maxLen);
char ui_read_choice_abcd(const char *prompt);
void ui_print_header(const char *title);
void ui_pause(void);

#endif /* UI_H */
