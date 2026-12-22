#ifndef MAIN_H
#define MAIN_H

/* Module M9: application shell declarations (menu / dispatch / run loop). */

#include "common.h"

void app_show_menu(void);
void app_dispatch(int choice, QuizSystem *sys);
void app_run(QuizSystem *sys);

#endif /* MAIN_H */
