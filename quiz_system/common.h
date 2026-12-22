#ifndef COMMON_H
#define COMMON_H

/* Module M1: common definitions - macros, structs and the global QuizSystem model. */

/* ---- Quiz parameters ---- */
#define QUESTION_COUNT 10
#define SCORE_PER_QUESTION 10

/* ---- Roles and built-in administrator ---- */
#define ROLE_ADMIN 'A'
#define ROLE_USER  'U'
#define ADMIN_USERNAME "admin"
#define ADMIN_PASSWORD "admin123"
#define ADMIN_NAME     "管理员"

/* ---- Score source ---- */
#define SOURCE_PRACTICE    'P'
#define SOURCE_COMPETITION 'C'

/* ---- Field widths in bytes (a Chinese char is usually 3 bytes in UTF-8) ---- */
#define USERNAME_LEN   20
#define PASSWORD_LEN   20
#define NAME_LEN       20
#define CLASS_LEN      30
#define STUDENT_ID_LEN 20
#define ROLE_LEN       2
#define Q_ID_LEN       12
#define Q_CONTENT_LEN  100
#define OPTION_LEN     50
#define CATEGORY_LEN   20
#define DIFFICULTY_LEN 10
#define EXPLANATION_LEN 100
#define S_ID_LEN       12
#define PLAYER_NAME_LEN 20
#define SOURCE_LEN     2
#define TIME_LEN       30
#define D_ID_LEN       12
#define ANSWER_LEN     2

/* ---- Data files ---- */
#define FILE_ACCOUNTS  "accounts.txt"
#define FILE_QUESTIONS "questions.txt"
#define FILE_SCORES    "scores.txt"
#define FILE_DETAILS   "details.txt"

/* ---- Entity structs (singly linked lists) ---- */
typedef struct Account {
    char username[USERNAME_LEN];
    char password[PASSWORD_LEN];
    char name[NAME_LEN];
    char className[CLASS_LEN];
    char studentId[STUDENT_ID_LEN];
    char role;                  /* ROLE_ADMIN or ROLE_USER */
    struct Account *next;
} Account;

typedef struct Question {
    char id[Q_ID_LEN];
    char content[Q_CONTENT_LEN];
    char optionA[OPTION_LEN];
    char optionB[OPTION_LEN];
    char optionC[OPTION_LEN];
    char optionD[OPTION_LEN];
    char answer;                /* 'A'..'D' */
    char category[CATEGORY_LEN];
    char difficulty[DIFFICULTY_LEN];
    char explanation[EXPLANATION_LEN];
    struct Question *next;
} Question;

typedef struct Score {
    char id[S_ID_LEN];
    char playerName[PLAYER_NAME_LEN];
    char source;                /* SOURCE_PRACTICE or SOURCE_COMPETITION */
    int totalQuestions;
    int correctCount;
    int totalScore;
    char time[TIME_LEN];
    struct Score *next;
} Score;

typedef struct AnswerDetail {
    char id[D_ID_LEN];
    char scoreId[S_ID_LEN];
    char questionId[Q_ID_LEN];
    char content[Q_CONTENT_LEN];
    char userAnswer;
    char correctAnswer;
    char isCorrect;             /* 'Y' or 'N' */
    int score;
    struct AnswerDetail *next;
} AnswerDetail;

/* ---- Central model: one object created in main, passed to every module ---- */
typedef struct QuizSystem {
    Account      *accountHead;
    Question     *questionHead;
    Score        *scoreHead;
    AnswerDetail *detailHead;

    int accountCount;
    int questionCount;
    int scoreCount;
    int detailCount;

    int  isLoggedIn;            /* 0 = guest, 1 = logged in */
    char loggedInName[NAME_LEN];
    char loggedInRole;          /* ROLE_ADMIN or ROLE_USER */
} QuizSystem;

/* ---- Common helper declarations (implemented in common.c) ---- */
void common_str_copy(char *dst, int dstSize, const char *src);
void common_trim_newline(char *s);

#endif /* COMMON_H */
