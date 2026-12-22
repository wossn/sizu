/* Module M8: answer detail - save, query by name, wrong-answer review. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "detail.h"
#include "score.h"
#include "question.h"
#include "ui.h"

/* Create a detail node. Return NULL on failure. */
AnswerDetail *detail_create(const char *id, const char *scoreId,
                            const char *questionId, const char *content,
                            char userAnswer, char correctAnswer, char isCorrect, int score)
{
    AnswerDetail *d;

    d = (AnswerDetail *)malloc(sizeof(AnswerDetail));
    if (d == NULL) {
        return NULL;
    }
    common_str_copy(d->id, D_ID_LEN, id);
    common_str_copy(d->scoreId, S_ID_LEN, scoreId);
    common_str_copy(d->questionId, Q_ID_LEN, questionId);
    common_str_copy(d->content, Q_CONTENT_LEN, content);
    d->userAnswer = userAnswer;
    d->correctAnswer = correctAnswer;
    d->isCorrect = isCorrect;
    d->score = score;
    d->next = NULL;
    return d;
}

/* Append a detail to the tail. */
int detail_add_tail(QuizSystem *sys, AnswerDetail *d)
{
    AnswerDetail *p;

    if (sys == NULL || d == NULL) {
        return -1;
    }
    d->next = NULL;
    if (sys->detailHead == NULL) {
        sys->detailHead = d;
    } else {
        for (p = sys->detailHead; p->next != NULL; p = p->next) {
            /* walk to tail */
        }
        p->next = d;
    }
    sys->detailCount++;
    return 0;
}

/* Print one detail. */
void detail_print_one(const AnswerDetail *d)
{
    if (d == NULL) {
        return;
    }
    printf("  [题 %s] %s\n", d->questionId, d->content);
    printf("    你的答案: %c | 正确答案: %c | %s | 得分 %d\n",
           d->userAnswer, d->correctAnswer,
           d->isCorrect == 'Y' ? "正确" : "错误", d->score);
}

/* Query all details of a name. Return number of detail rows. */
int detail_query_by_name(QuizSystem *sys, const char *name)
{
    Score *s;
    AnswerDetail *d;
    int total = 0;
    int inGroup;

    if (sys == NULL || name == NULL) {
        return 0;
    }
    for (s = sys->scoreHead; s != NULL; s = s->next) {
        if (strcmp(s->playerName, name) != 0) {
            continue;
        }
        inGroup = 0;
        for (d = sys->detailHead; d != NULL; d = d->next) {
            if (strcmp(d->scoreId, s->id) == 0) {
                if (!inGroup) {
                    printf("\n记录 %s（%s，得分 %d，%s）\n",
                           s->id, s->time, s->totalScore,
                           s->source == SOURCE_PRACTICE ? "练习" : "竞赛");
                    inGroup = 1;
                }
                detail_print_one(d);
                total++;
            }
        }
    }
    printf("\n共 %d 条答题明细。\n", total);
    return total;
}

/* Query wrong answers of a name. Return number of wrong rows. */
int detail_query_wrong_by_name(QuizSystem *sys, const char *name)
{
    Score *s;
    AnswerDetail *d;
    Question *q;
    int total = 0;
    int inGroup;

    if (sys == NULL || name == NULL) {
        return 0;
    }
    for (s = sys->scoreHead; s != NULL; s = s->next) {
        if (strcmp(s->playerName, name) != 0) {
            continue;
        }
        inGroup = 0;
        for (d = sys->detailHead; d != NULL; d = d->next) {
            if (strcmp(d->scoreId, s->id) != 0 || d->isCorrect != 'N') {
                continue;
            }
            if (!inGroup) {
                printf("\n记录 %s（%s，得分 %d）\n", s->id, s->time, s->totalScore);
                inGroup = 1;
            }
            printf("  [题 %s] %s\n", d->questionId, d->content);
            printf("    你的答案: %c | 正确答案: %c\n", d->userAnswer, d->correctAnswer);
            q = question_find_by_id(sys, d->questionId);
            printf("    解析: %s\n", q == NULL ? "（无解析）" : q->explanation);
            total++;
        }
    }
    printf("\n共 %d 道错题。\n", total);
    return total;
}

/* Return the number of details. */
int detail_count(QuizSystem *sys)
{
    return sys == NULL ? 0 : sys->detailCount;
}

/* Free the detail list. */
void detail_free_all(QuizSystem *sys)
{
    AnswerDetail *p;
    AnswerDetail *next;

    if (sys == NULL) {
        return;
    }
    p = sys->detailHead;
    while (p != NULL) {
        next = p->next;
        free(p);
        p = next;
    }
    sys->detailHead = NULL;
    sys->detailCount = 0;
}

/* UI: read name, choose all details / wrong answers only. */
void detail_query_ui(QuizSystem *sys)
{
    char name[PLAYER_NAME_LEN];
    int choice;

    ui_print_header("明细查询");
    ui_read_string("请输入姓名: ", name, sizeof(name));
    if (name[0] == '\0') {
        printf("姓名不能为空。\n");
        return;
    }
    printf("  1. 全部答题明细\n");
    printf("  2. 仅错题回顾\n");
    choice = ui_read_int("请选择: ");
    if (choice == 1) {
        detail_query_by_name(sys, name);
    } else if (choice == 2) {
        detail_query_wrong_by_name(sys, name);
    } else {
        printf("输入有误。\n");
    }
}
