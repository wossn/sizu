#ifndef COMPETITION_H
#define COMPETITION_H

/* Module M6: competition - login guard and competition entry. */

#include "common.h"

int  competition_require_login(QuizSystem *sys);
void competition_start_ui(QuizSystem *sys);

#endif /* COMPETITION_H */
