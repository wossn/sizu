/* Module M5: quiz flow - draw / answer / score / publish / save. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "common.h"
#include "quiz.h"
#include "question.h"
#include "score.h"
#include "detail.h"
#include "ui.h"

/* Next id based on the largest numeric suffix already present. */
static void next_id(char *buf, int bufSize, char prefix, int maxNum)
{
    snprintf(buf, bufSize, "%c%06d", prefix, maxNum + 1);
}

static int score_max_num(QuizSystem *sys)
{
    Score *p;
    int max = 0;
    long v;

    for (p = sys->scoreHead; p != NULL; p = p->next) {
        if (p->id[0] == 'S') {
            v = strtol(p->id + 1, NULL, 10);
            if (v > max) {
                max = (int)v;
            }
        }
    }
    return max;
}

static int detail_max_num(QuizSystem *sys)
{
    AnswerDetail *p;
    int max = 0;
    long v;

    for (p = sys->detailHead; p != NULL; p = p->next) {
        if (p->id[0] == 'D') {
            v = strtol(p->id + 1, NULL, 10);
            if (v > max) {
                max = (int)v;
            }
        }
    }
    return max;
}

/* Return 1 if the question bank has at least QUESTION_COUNT questions. */
int quiz_can_start(QuizSystem *sys)
{
    if (sys == NULL || sys->questionCount < QUESTION_COUNT) {
        printf("题库题目不足，至少需要 %d 道题（当前 %d 道）。\n",
               QUESTION_COUNT, sys == NULL ? 0 : sys->questionCount);
        return 0;
    }
    return 1;
}

/* Randomly draw QUESTION_COUNT unique questions. Return count on success, -1 on failure. */
int quiz_draw_questions(QuizSystem *sys, Question *selected[QUESTION_COUNT])
{
    static int seeded = 0;
    Question **pool;
    Question *p;
    int n;
    int i;
    int j;
    Question *tmp;

    if (sys == NULL || selected == NULL || sys->questionCount < QUESTION_COUNT) {
        return -1;
    }
    n = sys->questionCount;
    pool = (Question **)malloc((size_t)n * sizeof(Question *));
    if (pool == NULL) {
        return -1;
    }
    i = 0;
    for (p = sys->questionHead; p != NULL && i < n; p = p->next) {
        pool[i++] = p;
    }

    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }
    /* Fisher-Yates shuffle. */
    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        tmp = pool[i];
        pool[i] = pool[j];
        pool[j] = tmp;
    }
    for (i = 0; i < QUESTION_COUNT; i++) {
        selected[i] = pool[i];
    }
    free(pool);
    return QUESTION_COUNT;
}

/* Read A/B/C/D, upper-case, loop until valid. */
char quiz_read_answer(void)
{
    char buf[16];
    char c;

    for (;;) {
        printf("你的答案 (A/B/C/D): ");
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

/* Compute total score (10 for correct, 0 for wrong); correctCount output via pointer. */
int quiz_calc_score(char answers[QUESTION_COUNT], Question *selected[QUESTION_COUNT], int *correctCount)
{
    int i;
    int correct = 0;
    int total = 0;

    for (i = 0; i < QUESTION_COUNT; i++) {
        if (answers[i] == selected[i]->answer) {
            correct++;
            total += SCORE_PER_QUESTION;
        }
    }
    if (correctCount != NULL) {
        *correctCount = correct;
    }
    return total;
}

/* Publish answers, explanations and total score, then show accuracy. */
void quiz_publish_result(Question *selected[QUESTION_COUNT], char answers[QUESTION_COUNT],
                         int totalScore, int correctCount)
{
    int i;

    ui_print_header("答题结果");
    for (i = 0; i < QUESTION_COUNT; i++) {
        printf("\n第 %d 题: %s\n", i + 1, selected[i]->content);
        printf("你的答案: %c | 正确答案: %c | %s\n",
               answers[i], selected[i]->answer,
               answers[i] == selected[i]->answer ? "正确" : "错误");
        printf("解析: %s\n", selected[i]->explanation);
    }
    printf("\n总得分: %d\n", totalScore);
    quiz_show_accuracy(correctCount);
}

/* Show correct count / 10 and accuracy percentage. */
void quiz_show_accuracy(int correctCount)
{
    printf("答对 %d / %d 题，正确率 %d%%。\n",
           correctCount, QUESTION_COUNT, correctCount * 100 / QUESTION_COUNT);
}

/* Save one score and 10 details. Return 0 on success. */
int quiz_save_result(QuizSystem *sys, const char *playerName, char source,
                     Question *selected[QUESTION_COUNT], char answers[QUESTION_COUNT],
                     int correctCount, int totalScore)
{
    char scoreId[S_ID_LEN];
    char detailId[D_ID_LEN];
    char timeBuf[TIME_LEN];
    time_t t;
    struct tm *tm;
    Score *s;
    AnswerDetail *d;
    int i;

    t = time(NULL);
    tm = localtime(&t);
    if (tm != NULL) {
        strftime(timeBuf, sizeof(timeBuf), "%Y-%m-%d %H:%M:%S", tm);
    } else {
        common_str_copy(timeBuf, TIME_LEN, "");
    }

    next_id(scoreId, sizeof(scoreId), 'S', score_max_num(sys));
    s = score_create(scoreId, playerName, source, QUESTION_COUNT,
                     correctCount, totalScore, timeBuf);
    if (s == NULL || score_add_tail(sys, s) != 0) {
        free(s);
        return -1;
    }

    for (i = 0; i < QUESTION_COUNT; i++) {
        next_id(detailId, sizeof(detailId), 'D', detail_max_num(sys));
        d = detail_create(detailId, scoreId, selected[i]->id, selected[i]->content,
                          answers[i], selected[i]->answer,
                          answers[i] == selected[i]->answer ? 'Y' : 'N',
                          answers[i] == selected[i]->answer ? SCORE_PER_QUESTION : 0);
        if (d == NULL || detail_add_tail(sys, d) != 0) {
            free(d);
            return -1;
        }
    }
    return 0;
}

/* Shared quiz flow for practice and competition. */
int quiz_run(QuizSystem *sys, const char *playerName, char source)
{
    Question *selected[QUESTION_COUNT];
    char answers[QUESTION_COUNT];
    int correct = 0;
    int total;
    int i;

    if (!quiz_can_start(sys)) {
        return -1;
    }
    if (quiz_draw_questions(sys, selected) != QUESTION_COUNT) {
        printf("抽题失败。\n");
        return -1;
    }

    ui_print_header(source == SOURCE_COMPETITION ? "开始竞赛" : "开始练习");
    for (i = 0; i < QUESTION_COUNT; i++) {
        printf("\n===== 第 %d / %d 题 =====\n", i + 1, QUESTION_COUNT);
        printf("分类: %s | 难度: %s\n", selected[i]->category, selected[i]->difficulty);
        printf("题目: %s\n", selected[i]->content);
        printf("  A. %s\n", selected[i]->optionA);
        printf("  B. %s\n", selected[i]->optionB);
        printf("  C. %s\n", selected[i]->optionC);
        printf("  D. %s\n", selected[i]->optionD);
        answers[i] = quiz_read_answer();
    }

    total = quiz_calc_score(answers, selected, &correct);
    quiz_publish_result(selected, answers, total, correct);
    if (quiz_save_result(sys, playerName, source, selected, answers, correct, total) != 0) {
        printf("成绩保存失败。\n");
        return -1;
    }
    printf("成绩与答题明细已保存。\n");
    return 0;
}

/* UI: practice entry. */
void quiz_start_practice_ui(QuizSystem *sys)
{
    char name[PLAYER_NAME_LEN];

    ui_print_header("开始练习");
    ui_read_string("请输入姓名: ", name, sizeof(name));
    if (name[0] == '\0') {
        common_str_copy(name, PLAYER_NAME_LEN, "匿名");
    }
    (void)quiz_run(sys, name, SOURCE_PRACTICE);
}
