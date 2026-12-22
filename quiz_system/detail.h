#ifndef DETAIL_H
#define DETAIL_H

/* Module M8: answer detail - save, query by name, wrong-answer review. */

#include "common.h"

AnswerDetail *detail_create(const char *id, const char *scoreId,
                            const char *questionId, const char *content,
                            char userAnswer, char correctAnswer, char isCorrect, int score);
int      detail_add_tail(QuizSystem *sys, AnswerDetail *d);
void     detail_print_one(const AnswerDetail *d);
int      detail_query_by_name(QuizSystem *sys, const char *name);
int      detail_query_wrong_by_name(QuizSystem *sys, const char *name);
int      detail_count(QuizSystem *sys);
void     detail_free_all(QuizSystem *sys);

/* UI */
void     detail_query_ui(QuizSystem *sys);

#endif /* DETAIL_H */
