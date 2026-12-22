/* Module M7: score - save, query and rank, split by source. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "score.h"
#include "ui.h"

/* Create a score node. Return NULL on failure. */
Score *score_create(const char *id, const char *playerName, char source,
                    int total, int correct, int totalScore, const char *time)
{
    Score *s;

    s = (Score *)malloc(sizeof(Score));
    if (s == NULL) {
        return NULL;
    }
    common_str_copy(s->id, S_ID_LEN, id);
    common_str_copy(s->playerName, PLAYER_NAME_LEN, playerName);
    s->source = source;
    s->totalQuestions = total;
    s->correctCount = correct;
    s->totalScore = totalScore;
    common_str_copy(s->time, TIME_LEN, time);
    s->next = NULL;
    return s;
}

/* Append a score to the tail. */
int score_add_tail(QuizSystem *sys, Score *s)
{
    Score *p;

    if (sys == NULL || s == NULL) {
        return -1;
    }
    s->next = NULL;
    if (sys->scoreHead == NULL) {
        sys->scoreHead = s;
    } else {
        for (p = sys->scoreHead; p->next != NULL; p = p->next) {
            /* walk to tail */
        }
        p->next = s;
    }
    sys->scoreCount++;
    return 0;
}

/* Find a score by id. */
Score *score_find_by_id(QuizSystem *sys, const char *id)
{
    Score *p;

    if (sys == NULL || id == NULL) {
        return NULL;
    }
    for (p = sys->scoreHead; p != NULL; p = p->next) {
        if (strcmp(p->id, id) == 0) {
            return p;
        }
    }
    return NULL;
}

/* Print one score, with its source label. */
void score_print_one(const Score *s)
{
    const char *label;

    if (s == NULL) {
        return;
    }
    label = (s->source == SOURCE_PRACTICE) ? "练习" : "竞赛";
    printf("[%s] 记录 %s | 姓名: %s | 答对 %d/%d | 得分 %d | 时间: %s\n",
           label, s->id, s->playerName, s->correctCount, s->totalQuestions,
           s->totalScore, s->time);
}

/* Print scores of one source only. */
void score_print_by_source(QuizSystem *sys, char source)
{
    Score *p;
    int count = 0;

    if (sys == NULL) {
        return;
    }
    for (p = sys->scoreHead; p != NULL; p = p->next) {
        if (p->source == source) {
            score_print_one(p);
            count++;
        }
    }
    if (count == 0) {
        printf("暂无%s成绩记录。\n", source == SOURCE_PRACTICE ? "练习" : "竞赛");
    } else {
        printf("共 %d 条记录。\n", count);
    }
}

/* qsort comparator: totalScore descending. */
static int cmp_score_desc(const void *pa, const void *pb)
{
    Score *a = *(Score * const *)pa;
    Score *b = *(Score * const *)pb;

    if (a->totalScore < b->totalScore) {
        return 1;
    }
    if (a->totalScore > b->totalScore) {
        return -1;
    }
    return 0;
}

/* Rank one source by totalScore desc; ties share the same rank (1,1,3). */
void score_rank_by_source(QuizSystem *sys, char source)
{
    Score **arr;
    Score *p;
    int n = 0;
    int i;
    int rank = 0;
    int prevScore = -1;
    int havePrev = 0;

    if (sys == NULL) {
        return;
    }
    for (p = sys->scoreHead; p != NULL; p = p->next) {
        if (p->source == source) {
            n++;
        }
    }
    if (n == 0) {
        printf("暂无%s成绩，无法排名。\n",
               source == SOURCE_PRACTICE ? "练习" : "竞赛");
        return;
    }

    arr = (Score **)malloc((size_t)n * sizeof(Score *));
    if (arr == NULL) {
        printf("排名失败（内存不足）。\n");
        return;
    }
    i = 0;
    for (p = sys->scoreHead; p != NULL && i < n; p = p->next) {
        if (p->source == source) {
            arr[i++] = p;
        }
    }
    qsort(arr, (size_t)n, sizeof(Score *), cmp_score_desc);

    printf("\n----- %s成绩排名 -----\n",
           source == SOURCE_PRACTICE ? "练习" : "竞赛");
    for (i = 0; i < n; i++) {
        if (!havePrev || arr[i]->totalScore != prevScore) {
            rank = i + 1;
            prevScore = arr[i]->totalScore;
            havePrev = 1;
        }
        printf("第 %d 名 | %s | 得分 %d | 答对 %d/%d | %s\n",
               rank, arr[i]->playerName, arr[i]->totalScore,
               arr[i]->correctCount, arr[i]->totalQuestions, arr[i]->time);
    }
    free(arr);
}

/* Clear the score list. */
void score_clear_all(QuizSystem *sys)
{
    Score *p;
    Score *next;

    if (sys == NULL) {
        return;
    }
    p = sys->scoreHead;
    while (p != NULL) {
        next = p->next;
        free(p);
        p = next;
    }
    sys->scoreHead = NULL;
    sys->scoreCount = 0;
}

/* Return the number of scores. */
int score_count(QuizSystem *sys)
{
    return sys == NULL ? 0 : sys->scoreCount;
}

/* Free the score list. */
void score_free_all(QuizSystem *sys)
{
    score_clear_all(sys);
}

/* UI: query scores (practice board / competition board). */
void score_query_ui(QuizSystem *sys)
{
    int choice;

    ui_print_header("成绩查询");
    printf("  1. 练习成绩\n");
    printf("  2. 竞赛成绩\n");
    choice = ui_read_int("请选择: ");
    if (choice == 1) {
        score_print_by_source(sys, SOURCE_PRACTICE);
    } else if (choice == 2) {
        score_print_by_source(sys, SOURCE_COMPETITION);
    } else {
        printf("输入有误。\n");
    }
}

/* UI: rank scores (practice board / competition board). */
void score_rank_ui(QuizSystem *sys)
{
    int choice;

    ui_print_header("成绩排名");
    printf("  1. 练习成绩\n");
    printf("  2. 竞赛成绩\n");
    choice = ui_read_int("请选择: ");
    if (choice == 1) {
        score_rank_by_source(sys, SOURCE_PRACTICE);
    } else if (choice == 2) {
        score_rank_by_source(sys, SOURCE_COMPETITION);
    } else {
        printf("输入有误。\n");
    }
}

/* UI: clear scores. */
void score_clear_ui(QuizSystem *sys)
{
    char confirm[8];

    ui_print_header("清空成绩");
    printf("此操作将删除全部成绩记录，且不可恢复。\n");
    ui_read_string("再次输入 yes 确认: ", confirm, sizeof(confirm));
    if (strcmp(confirm, "yes") != 0) {
        printf("已取消。\n");
        return;
    }
    score_clear_all(sys);
    printf("成绩已清空。\n");
}
