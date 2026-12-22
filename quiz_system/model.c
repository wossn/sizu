/* Module M2: data model - init / free the whole system. */

#include <stdio.h>
#include <string.h>
#include "common.h"
#include "model.h"
#include "account.h"
#include "question.h"
#include "score.h"
#include "detail.h"

/* Initialize every list head, counter and login field to a clean state. */
void model_init(QuizSystem *sys)
{
    if (sys == NULL) {
        return;
    }
    sys->accountHead  = NULL;
    sys->questionHead = NULL;
    sys->scoreHead    = NULL;
    sys->detailHead   = NULL;

    sys->accountCount  = 0;
    sys->questionCount = 0;
    sys->scoreCount    = 0;
    sys->detailCount   = 0;

    sys->isLoggedIn = 0;
    sys->loggedInName[0] = '\0';
    sys->loggedInRole = ROLE_USER;
}

/* Release all linked lists before program exit. */
void model_free(QuizSystem *sys)
{
    if (sys == NULL) {
        return;
    }
    account_free_all(sys);
    question_free_all(sys);
    score_free_all(sys);
    detail_free_all(sys);
}
