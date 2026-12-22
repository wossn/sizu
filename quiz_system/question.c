/* Module M4: question bank - add / view / query / update / delete. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "question.h"
#include "account.h"
#include "ui.h"

/* Generate the next unique question id, e.g. Q001. */
static void next_question_id(QuizSystem *sys, char *buf, int bufSize)
{
    Question *p;
    int max = 0;
    long v;

    for (p = sys->questionHead; p != NULL; p = p->next) {
        if (p->id[0] == 'Q') {
            v = strtol(p->id + 1, NULL, 10);
            if (v > max) {
                max = (int)v;
            }
        }
    }
    snprintf(buf, bufSize, "Q%03d", max + 1);
}

/* Create a question node. Return NULL on failure. */
Question *question_create(const char *id, const char *content,
                          const char *a, const char *b, const char *c, const char *d,
                          char answer, const char *category, const char *difficulty,
                          const char *explanation)
{
    Question *q;

    q = (Question *)malloc(sizeof(Question));
    if (q == NULL) {
        return NULL;
    }
    common_str_copy(q->id, Q_ID_LEN, id);
    common_str_copy(q->content, Q_CONTENT_LEN, content);
    common_str_copy(q->optionA, OPTION_LEN, a);
    common_str_copy(q->optionB, OPTION_LEN, b);
    common_str_copy(q->optionC, OPTION_LEN, c);
    common_str_copy(q->optionD, OPTION_LEN, d);
    q->answer = answer;
    common_str_copy(q->category, CATEGORY_LEN, category);
    common_str_copy(q->difficulty, DIFFICULTY_LEN, difficulty);
    common_str_copy(q->explanation, EXPLANATION_LEN, explanation);
    q->next = NULL;
    return q;
}

/* Append a question to the tail. Return 0 on success, -1 on failure. */
int question_add_tail(QuizSystem *sys, Question *q)
{
    Question *p;

    if (sys == NULL || q == NULL) {
        return -1;
    }
    q->next = NULL;
    if (sys->questionHead == NULL) {
        sys->questionHead = q;
    } else {
        for (p = sys->questionHead; p->next != NULL; p = p->next) {
            /* walk to tail */
        }
        p->next = q;
    }
    sys->questionCount++;
    return 0;
}

/* Find a question by id. */
Question *question_find_by_id(QuizSystem *sys, const char *id)
{
    Question *p;

    if (sys == NULL || id == NULL) {
        return NULL;
    }
    for (p = sys->questionHead; p != NULL; p = p->next) {
        if (strcmp(p->id, id) == 0) {
            return p;
        }
    }
    return NULL;
}

/* Overwrite an existing node with new info (keep next). */
int question_update(Question *q, const Question *newInfo)
{
    if (q == NULL || newInfo == NULL) {
        return -1;
    }
    common_str_copy(q->id, Q_ID_LEN, newInfo->id);
    common_str_copy(q->content, Q_CONTENT_LEN, newInfo->content);
    common_str_copy(q->optionA, OPTION_LEN, newInfo->optionA);
    common_str_copy(q->optionB, OPTION_LEN, newInfo->optionB);
    common_str_copy(q->optionC, OPTION_LEN, newInfo->optionC);
    common_str_copy(q->optionD, OPTION_LEN, newInfo->optionD);
    q->answer = newInfo->answer;
    common_str_copy(q->category, CATEGORY_LEN, newInfo->category);
    common_str_copy(q->difficulty, DIFFICULTY_LEN, newInfo->difficulty);
    common_str_copy(q->explanation, EXPLANATION_LEN, newInfo->explanation);
    return 0;
}

/* Delete a question by id, keeping the predecessor link. */
int question_delete_by_id(QuizSystem *sys, const char *id)
{
    Question *p;
    Question *prev = NULL;

    if (sys == NULL || id == NULL) {
        return -1;
    }
    for (p = sys->questionHead; p != NULL; prev = p, p = p->next) {
        if (strcmp(p->id, id) == 0) {
            if (prev == NULL) {
                sys->questionHead = p->next;
            } else {
                prev->next = p->next;
            }
            free(p);
            sys->questionCount--;
            return 0;
        }
    }
    return -1;
}

/* Print one question. */
void question_print_one(const Question *q)
{
    if (q == NULL) {
        return;
    }
    printf("\n[题号 %s] 分类: %s | 难度: %s\n", q->id, q->category, q->difficulty);
    printf("题目: %s\n", q->content);
    printf("  A. %s\n", q->optionA);
    printf("  B. %s\n", q->optionB);
    printf("  C. %s\n", q->optionC);
    printf("  D. %s\n", q->optionD);
    printf("正确答案: %c\n", q->answer);
    printf("解析: %s\n", q->explanation);
}

/* Print all questions. */
void question_print_all(QuizSystem *sys)
{
    Question *p;

    if (sys == NULL) {
        return;
    }
    if (sys->questionHead == NULL) {
        printf("题库为空。\n");
        return;
    }
    for (p = sys->questionHead; p != NULL; p = p->next) {
        question_print_one(p);
    }
    printf("\n共 %d 道题。\n", sys->questionCount);
}

/* Query by id / category / content keyword. Return number of matches. */
int question_query(QuizSystem *sys, const char *keyword)
{
    Question *p;
    int count = 0;

    if (sys == NULL || keyword == NULL || keyword[0] == '\0') {
        return 0;
    }
    for (p = sys->questionHead; p != NULL; p = p->next) {
        if (strstr(p->id, keyword) != NULL ||
            strstr(p->category, keyword) != NULL ||
            strstr(p->content, keyword) != NULL) {
            question_print_one(p);
            count++;
        }
    }
    printf("\n找到 %d 道匹配的题目。\n", count);
    return count;
}

/* Return the number of questions. */
int question_count(QuizSystem *sys)
{
    return sys == NULL ? 0 : sys->questionCount;
}

/* Free the question list. */
void question_free_all(QuizSystem *sys)
{
    Question *p;
    Question *next;

    if (sys == NULL) {
        return;
    }
    p = sys->questionHead;
    while (p != NULL) {
        next = p->next;
        free(p);
        p = next;
    }
    sys->questionHead = NULL;
    sys->questionCount = 0;
}

/* UI: add a question. */
void question_add_ui(QuizSystem *sys)
{
    char id[Q_ID_LEN];
    char content[Q_CONTENT_LEN];
    char a[OPTION_LEN];
    char b[OPTION_LEN];
    char c[OPTION_LEN];
    char d[OPTION_LEN];
    char category[CATEGORY_LEN];
    char difficulty[DIFFICULTY_LEN];
    char explanation[EXPLANATION_LEN];
    char answer;
    Question *q;

    ui_print_header("添加题目");
    next_question_id(sys, id, sizeof(id));
    printf("自动分配题号: %s\n", id);
    ui_read_string("题目内容: ", content, sizeof(content));
    ui_read_string("选项 A: ", a, sizeof(a));
    ui_read_string("选项 B: ", b, sizeof(b));
    ui_read_string("选项 C: ", c, sizeof(c));
    ui_read_string("选项 D: ", d, sizeof(d));
    answer = ui_read_choice_abcd("正确答案 (A/B/C/D): ");
    ui_read_string("分类: ", category, sizeof(category));
    ui_read_string("难度: ", difficulty, sizeof(difficulty));
    ui_read_string("解析: ", explanation, sizeof(explanation));

    q = question_create(id, content, a, b, c, d, answer, category, difficulty, explanation);
    if (q == NULL || question_add_tail(sys, q) != 0) {
        printf("添加失败（内存不足）。\n");
        free(q);
        return;
    }
    printf("添加成功，题号 %s。\n", id);
}

/* UI: view the question bank. */
void question_view_ui(QuizSystem *sys)
{
    ui_print_header("查看题库");
    question_print_all(sys);
}

/* UI: query questions. */
void question_query_ui(QuizSystem *sys)
{
    char keyword[Q_CONTENT_LEN];

    ui_print_header("查询题目");
    ui_read_string("输入题号 / 分类 / 内容关键字: ", keyword, sizeof(keyword));
    question_query(sys, keyword);
}

/* UI: update a question. */
void question_update_ui(QuizSystem *sys)
{
    char id[Q_ID_LEN];
    Question *old;
    Question newInfo;

    ui_print_header("修改题目");
    ui_read_string("要修改的题号: ", id, sizeof(id));
    old = question_find_by_id(sys, id);
    if (old == NULL) {
        printf("未找到题号 %s。\n", id);
        return;
    }
    printf("当前题目如下，请重新输入各字段：\n");
    question_print_one(old);

    common_str_copy(newInfo.id, Q_ID_LEN, old->id);
    ui_read_string("题目内容: ", newInfo.content, sizeof(newInfo.content));
    ui_read_string("选项 A: ", newInfo.optionA, sizeof(newInfo.optionA));
    ui_read_string("选项 B: ", newInfo.optionB, sizeof(newInfo.optionB));
    ui_read_string("选项 C: ", newInfo.optionC, sizeof(newInfo.optionC));
    ui_read_string("选项 D: ", newInfo.optionD, sizeof(newInfo.optionD));
    newInfo.answer = ui_read_choice_abcd("正确答案 (A/B/C/D): ");
    ui_read_string("分类: ", newInfo.category, sizeof(newInfo.category));
    ui_read_string("难度: ", newInfo.difficulty, sizeof(newInfo.difficulty));
    ui_read_string("解析: ", newInfo.explanation, sizeof(newInfo.explanation));
    newInfo.next = NULL;

    if (question_update(old, &newInfo) == 0) {
        printf("修改成功。\n");
    } else {
        printf("修改失败。\n");
    }
}

/* UI: delete a question. */
void question_delete_ui(QuizSystem *sys)
{
    char id[Q_ID_LEN];
    char confirm[Q_ID_LEN];

    ui_print_header("删除题目");
    ui_read_string("要删除的题号: ", id, sizeof(id));
    if (question_find_by_id(sys, id) == NULL) {
        printf("未找到题号 %s。\n", id);
        return;
    }
    ui_read_string("请再次输入题号以确认删除: ", confirm, sizeof(confirm));
    if (strcmp(id, confirm) != 0) {
        printf("两次输入不一致，取消删除。\n");
        return;
    }
    if (question_delete_by_id(sys, id) == 0) {
        printf("删除成功。\n");
    } else {
        printf("删除失败。\n");
    }
}

/* Question management entry (admin guard inside). */
void question_management_ui(QuizSystem *sys)
{
    int choice;

    if (!admin_require_admin(sys)) {
        return;
    }
    for (;;) {
        printf("\n----- 题库管理 -----\n");
        printf("  1. 添加题目\n");
        printf("  2. 查看题库\n");
        printf("  3. 查询题目\n");
        printf("  4. 修改题目\n");
        printf("  5. 删除题目\n");
        printf("  0. 返回主菜单\n");
        choice = ui_read_int("请选择: ");
        switch (choice) {
        case 1: question_add_ui(sys);    break;
        case 2: question_view_ui(sys);   break;
        case 3: question_query_ui(sys);  break;
        case 4: question_update_ui(sys); break;
        case 5: question_delete_ui(sys); break;
        case 0: return;
        default: printf("输入有误，请重试。\n"); break;
        }
    }
}
