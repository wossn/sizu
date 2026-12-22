/* Module M6: competition - login guard and competition entry. */

#include <stdio.h>
#include "common.h"
#include "competition.h"
#include "account.h"
#include "quiz.h"

/* Check login before competition. Return 1 if allowed. */
int competition_require_login(QuizSystem *sys)
{
    if (!account_is_logged_in(sys)) {
        printf("参加竞赛前请先登录。\n");
        return 0;
    }
    return 1;
}

/* UI: competition entry. */
void competition_start_ui(QuizSystem *sys)
{
    if (!competition_require_login(sys)) {
        return;
    }
    /* A player may join many times, no extra limit. */
    (void)quiz_run(sys, sys->loggedInName, SOURCE_COMPETITION);
}
