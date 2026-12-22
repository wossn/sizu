#ifndef SCORE_H
#define SCORE_H

/* Module M7: score - save, query and rank by source (practice / competition). */

#include "common.h"

Score *score_create(const char *id, const char *playerName, char source,
                    int total, int correct, int totalScore, const char *time);
int    score_add_tail(QuizSystem *sys, Score *s);
Score *score_find_by_id(QuizSystem *sys, const char *id);
void   score_print_one(const Score *s);
void   score_print_by_source(QuizSystem *sys, char source);
void   score_rank_by_source(QuizSystem *sys, char source);
void   score_clear_all(QuizSystem *sys);
int    score_count(QuizSystem *sys);
void   score_free_all(QuizSystem *sys);

/* UI */
void   score_query_ui(QuizSystem *sys);
void   score_rank_ui(QuizSystem *sys);
void   score_clear_ui(QuizSystem *sys);

#endif /* SCORE_H */
