#ifndef QUESTION_H
#define QUESTION_H

/* Module M4: question bank - add / view / query / update / delete. */

#include "common.h"

Question *question_create(const char *id, const char *content,
                          const char *a, const char *b, const char *c, const char *d,
                          char answer, const char *category, const char *difficulty,
                          const char *explanation);
int       question_add_tail(QuizSystem *sys, Question *q);
Question *question_find_by_id(QuizSystem *sys, const char *id);
int       question_update(Question *q, const Question *newInfo);
int       question_delete_by_id(QuizSystem *sys, const char *id);
void      question_print_one(const Question *q);
void      question_print_all(QuizSystem *sys);
int       question_query(QuizSystem *sys, const char *keyword);
int       question_count(QuizSystem *sys);
void      question_free_all(QuizSystem *sys);

/* UI: only reachable through question_management_ui (admin check inside). */
void      question_add_ui(QuizSystem *sys);
void      question_view_ui(QuizSystem *sys);
void      question_query_ui(QuizSystem *sys);
void      question_update_ui(QuizSystem *sys);
void      question_delete_ui(QuizSystem *sys);
void      question_management_ui(QuizSystem *sys);

#endif /* QUESTION_H */
