/* Module M10: storage - read / write the four fixed-width text files. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "account.h"
#include "question.h"
#include "score.h"
#include "detail.h"
#include "storage.h"

/* ---- Fixed-width layout (bytes) ----
 * accounts.txt : username20 password20 name20 className30 studentId20 role2
 * questions.txt: id12 content100 optA50 optB50 optC50 optD50 answer2 cat20 diff10 expl100
 * scores.txt   : id12 playerName20 source2 totalQ6 correct6 score6 time30
 * details.txt  : id12 scoreId12 questionId12 content100 userAns2 corrAns2 isCorrect2 score6
 * Write with left-aligned widths; read with fgets + strncpy by offset (NUL-terminate).
 */

#define LINE_BUF 1024

/* Cut one fixed-width field out of a line and trim trailing padding spaces. */
static void cut_field(char *dst, int dstSize, const char *line, int *offset, int width)
{
    int n = width;

    if (dstSize <= 0) {
        return;
    }
    if (n > dstSize - 1) {
        n = dstSize - 1;
    }
    if (n < 0) {
        n = 0;
    }
    if (*offset < 0) {
        *offset = 0;
    }
    strncpy(dst, line + *offset, (size_t)n);
    dst[n] = '\0';
    while (n > 0 && dst[n - 1] == ' ') {
        dst[n - 1] = '\0';
        n--;
    }
    *offset += width;
}

/* Load all four files. */
int storage_load_all(QuizSystem *sys)
{
    storage_load_accounts(sys, FILE_ACCOUNTS);
    storage_load_questions(sys, FILE_QUESTIONS);
    storage_load_scores(sys, FILE_SCORES);
    storage_load_details(sys, FILE_DETAILS);
    return 0;
}

/* Load accounts (six fields). */
int storage_load_accounts(QuizSystem *sys, const char *path)
{
    FILE *f;
    char line[LINE_BUF];
    char username[USERNAME_LEN];
    char password[PASSWORD_LEN];
    char name[NAME_LEN];
    char className[CLASS_LEN];
    char studentId[STUDENT_ID_LEN];
    char role[8];
    Account *a;
    int off;

    if (sys == NULL || path == NULL) {
        return -1;
    }
    f = fopen(path, "r");
    if (f == NULL) {
        return -1;                 /* normal on first run */
    }
    while (1) {
        memset(line, 0, sizeof(line));
        if (fgets(line, sizeof(line), f) == NULL) {
            break;
        }
        common_trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }
        off = 0;
        cut_field(username, sizeof(username), line, &off, 20);
        cut_field(password, sizeof(password), line, &off, 20);
        cut_field(name, sizeof(name), line, &off, 20);
        cut_field(className, sizeof(className), line, &off, 30);
        cut_field(studentId, sizeof(studentId), line, &off, 20);
        cut_field(role, sizeof(role), line, &off, 2);
        a = account_create(username, password, name, className, studentId, role[0]);
        if (a != NULL) {
            (void)account_add_tail(sys, a);
        }
    }
    fclose(f);
    return 0;
}

/* Load questions. */
int storage_load_questions(QuizSystem *sys, const char *path)
{
    FILE *f;
    char line[LINE_BUF];
    char id[Q_ID_LEN];
    char content[Q_CONTENT_LEN];
    char a[OPTION_LEN];
    char b[OPTION_LEN];
    char c[OPTION_LEN];
    char d[OPTION_LEN];
    char answer[8];
    char category[CATEGORY_LEN];
    char difficulty[DIFFICULTY_LEN];
    char explanation[EXPLANATION_LEN];
    Question *q;
    int off;

    if (sys == NULL || path == NULL) {
        return -1;
    }
    f = fopen(path, "r");
    if (f == NULL) {
        return -1;
    }
    while (1) {
        memset(line, 0, sizeof(line));
        if (fgets(line, sizeof(line), f) == NULL) {
            break;
        }
        common_trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }
        off = 0;
        cut_field(id, sizeof(id), line, &off, 12);
        cut_field(content, sizeof(content), line, &off, 100);
        cut_field(a, sizeof(a), line, &off, 50);
        cut_field(b, sizeof(b), line, &off, 50);
        cut_field(c, sizeof(c), line, &off, 50);
        cut_field(d, sizeof(d), line, &off, 50);
        cut_field(answer, sizeof(answer), line, &off, 2);
        cut_field(category, sizeof(category), line, &off, 20);
        cut_field(difficulty, sizeof(difficulty), line, &off, 10);
        cut_field(explanation, sizeof(explanation), line, &off, 100);
        q = question_create(id, content, a, b, c, d, answer[0],
                            category, difficulty, explanation);
        if (q != NULL) {
            (void)question_add_tail(sys, q);
        }
    }
    fclose(f);
    return 0;
}

/* Load scores (with source). */
int storage_load_scores(QuizSystem *sys, const char *path)
{
    FILE *f;
    char line[LINE_BUF];
    char id[S_ID_LEN];
    char playerName[PLAYER_NAME_LEN];
    char source[8];
    char total[16];
    char correct[16];
    char score[16];
    char time[TIME_LEN];
    Score *s;
    int off;

    if (sys == NULL || path == NULL) {
        return -1;
    }
    f = fopen(path, "r");
    if (f == NULL) {
        return -1;
    }
    while (1) {
        memset(line, 0, sizeof(line));
        if (fgets(line, sizeof(line), f) == NULL) {
            break;
        }
        common_trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }
        off = 0;
        cut_field(id, sizeof(id), line, &off, 12);
        cut_field(playerName, sizeof(playerName), line, &off, 20);
        cut_field(source, sizeof(source), line, &off, 2);
        cut_field(total, sizeof(total), line, &off, 6);
        cut_field(correct, sizeof(correct), line, &off, 6);
        cut_field(score, sizeof(score), line, &off, 6);
        cut_field(time, sizeof(time), line, &off, 30);
        s = score_create(id, playerName, source[0], atoi(total), atoi(correct),
                         atoi(score), time);
        if (s != NULL) {
            (void)score_add_tail(sys, s);
        }
    }
    fclose(f);
    return 0;
}

/* Load details. */
int storage_load_details(QuizSystem *sys, const char *path)
{
    FILE *f;
    char line[LINE_BUF];
    char id[D_ID_LEN];
    char scoreId[S_ID_LEN];
    char questionId[Q_ID_LEN];
    char content[Q_CONTENT_LEN];
    char userAnswer[8];
    char correctAnswer[8];
    char isCorrect[8];
    char score[16];
    AnswerDetail *d;
    int off;

    if (sys == NULL || path == NULL) {
        return -1;
    }
    f = fopen(path, "r");
    if (f == NULL) {
        return -1;
    }
    while (1) {
        memset(line, 0, sizeof(line));
        if (fgets(line, sizeof(line), f) == NULL) {
            break;
        }
        common_trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }
        off = 0;
        cut_field(id, sizeof(id), line, &off, 12);
        cut_field(scoreId, sizeof(scoreId), line, &off, 12);
        cut_field(questionId, sizeof(questionId), line, &off, 12);
        cut_field(content, sizeof(content), line, &off, 100);
        cut_field(userAnswer, sizeof(userAnswer), line, &off, 2);
        cut_field(correctAnswer, sizeof(correctAnswer), line, &off, 2);
        cut_field(isCorrect, sizeof(isCorrect), line, &off, 2);
        cut_field(score, sizeof(score), line, &off, 6);
        d = detail_create(id, scoreId, questionId, content, userAnswer[0],
                          correctAnswer[0], isCorrect[0], atoi(score));
        if (d != NULL) {
            (void)detail_add_tail(sys, d);
        }
    }
    fclose(f);
    return 0;
}

/* Save all four files. */
int storage_save_all(QuizSystem *sys)
{
    int ok = 0;

    if (storage_save_accounts(sys, FILE_ACCOUNTS) == 0) {
        ok++;
    }
    if (storage_save_questions(sys, FILE_QUESTIONS) == 0) {
        ok++;
    }
    if (storage_save_scores(sys, FILE_SCORES) == 0) {
        ok++;
    }
    if (storage_save_details(sys, FILE_DETAILS) == 0) {
        ok++;
    }
    return ok == 4 ? 0 : -1;
}

/* Save accounts (six fields). */
int storage_save_accounts(QuizSystem *sys, const char *path)
{
    FILE *f;
    Account *p;

    if (sys == NULL || path == NULL) {
        return -1;
    }
    f = fopen(path, "w");
    if (f == NULL) {
        return -1;
    }
    for (p = sys->accountHead; p != NULL; p = p->next) {
        fprintf(f, "%-20s%-20s%-20s%-30s%-20s%-2c\n",
                p->username, p->password, p->name, p->className,
                p->studentId, p->role);
    }
    fclose(f);
    return 0;
}

/* Save questions. */
int storage_save_questions(QuizSystem *sys, const char *path)
{
    FILE *f;
    Question *q;

    if (sys == NULL || path == NULL) {
        return -1;
    }
    f = fopen(path, "w");
    if (f == NULL) {
        return -1;
    }
    for (q = sys->questionHead; q != NULL; q = q->next) {
        fprintf(f, "%-12s%-100s%-50s%-50s%-50s%-50s%-2c%-20s%-10s%-100s\n",
                q->id, q->content, q->optionA, q->optionB, q->optionC,
                q->optionD, q->answer, q->category, q->difficulty, q->explanation);
    }
    fclose(f);
    return 0;
}

/* Save scores (with source). */
int storage_save_scores(QuizSystem *sys, const char *path)
{
    FILE *f;
    Score *s;

    if (sys == NULL || path == NULL) {
        return -1;
    }
    f = fopen(path, "w");
    if (f == NULL) {
        return -1;
    }
    for (s = sys->scoreHead; s != NULL; s = s->next) {
        fprintf(f, "%-12s%-20s%-2c%-6d%-6d%-6d%-30s\n",
                s->id, s->playerName, s->source, s->totalQuestions,
                s->correctCount, s->totalScore, s->time);
    }
    fclose(f);
    return 0;
}

/* Save details. */
int storage_save_details(QuizSystem *sys, const char *path)
{
    FILE *f;
    AnswerDetail *d;

    if (sys == NULL || path == NULL) {
        return -1;
    }
    f = fopen(path, "w");
    if (f == NULL) {
        return -1;
    }
    for (d = sys->detailHead; d != NULL; d = d->next) {
        fprintf(f, "%-12s%-12s%-12s%-100s%-2c%-2c%-2c%-6d\n",
                d->id, d->scoreId, d->questionId, d->content,
                d->userAnswer, d->correctAnswer, d->isCorrect, d->score);
    }
    fclose(f);
    return 0;
}
