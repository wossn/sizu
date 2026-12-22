#ifndef STORAGE_H
#define STORAGE_H

/* Module M10: storage - read / write the four fixed-width text files. */

#include "common.h"

/* Load all / single file, return 0 on success */
int storage_load_all(QuizSystem *sys);
int storage_load_accounts(QuizSystem *sys, const char *path);
int storage_load_questions(QuizSystem *sys, const char *path);
int storage_load_scores(QuizSystem *sys, const char *path);
int storage_load_details(QuizSystem *sys, const char *path);

/* Save all / single file, return 0 on success */
int storage_save_all(QuizSystem *sys);
int storage_save_accounts(QuizSystem *sys, const char *path);
int storage_save_questions(QuizSystem *sys, const char *path);
int storage_save_scores(QuizSystem *sys, const char *path);
int storage_save_details(QuizSystem *sys, const char *path);

#endif /* STORAGE_H */
