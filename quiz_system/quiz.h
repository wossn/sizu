#ifndef QUIZ_H
#define QUIZ_H

/* Module M5: quiz flow - draw / answer / score / publish / save (shared by practice & competition). */

#include "common.h"

int  quiz_can_start(QuizSystem *sys);
int  quiz_draw_questions(QuizSystem *sys, Question *selected[QUESTION_COUNT]);
char quiz_read_answer(void);
int  quiz_calc_score(char answers[QUESTION_COUNT], Question *selected[QUESTION_COUNT], int *correctCount);
void quiz_publish_result(Question *selected[QUESTION_COUNT], char answers[QUESTION_COUNT],
                         int totalScore, int correctCount);
void quiz_show_accuracy(int correctCount);
int  quiz_save_result(QuizSystem *sys, const char *playerName, char source,
                      Question *selected[QUESTION_COUNT], char answers[QUESTION_COUNT],
                      int correctCount, int totalScore);
int  quiz_run(QuizSystem *sys, const char *playerName, char source);

/* UI: practice entry */
void quiz_start_practice_ui(QuizSystem *sys);

#endif /* QUIZ_H */
