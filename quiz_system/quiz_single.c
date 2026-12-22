/*
 * 环保知识问答竞赛 —— 单文件可运行版
 *
 * 编译: gcc -std=c11 -Wall -Wextra -o quiz quiz_single.c
 * 运行: ./quiz   （Windows 下为 quiz.exe）
 *
 * 已内置 30 道环保题，启动即可直接练习 / 竞赛，无需额外题库文件。
 * 管理员账号 admin / admin123（竞赛需登录，练习无需登录）。
 * 数据自动保存在 accounts.txt / questions.txt / scores.txt / details.txt。
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#endif

/* ==================== 宏定义 ==================== */
#define QUESTION_COUNT 10
#define SCORE_PER_QUESTION 10

#define ROLE_ADMIN 'A'
#define ROLE_USER  'U'
#define ADMIN_USERNAME "admin"
#define ADMIN_PASSWORD "admin123"
#define ADMIN_NAME     "管理员"

#define SOURCE_PRACTICE    'P'
#define SOURCE_COMPETITION 'C'

#define USERNAME_LEN    20
#define PASSWORD_LEN    20
#define NAME_LEN        20
#define CLASS_LEN       30
#define STUDENT_ID_LEN  20
#define ROLE_LEN        2
#define Q_ID_LEN        12
#define Q_CONTENT_LEN   100
#define OPTION_LEN      50
#define CATEGORY_LEN    20
#define DIFFICULTY_LEN  10
#define EXPLANATION_LEN 100
#define S_ID_LEN        12
#define PLAYER_NAME_LEN 20
#define SOURCE_LEN      2
#define TIME_LEN        30
#define D_ID_LEN        12
#define ANSWER_LEN      2

#define FILE_ACCOUNTS  "accounts.txt"
#define FILE_QUESTIONS "questions.txt"
#define FILE_SCORES    "scores.txt"
#define FILE_DETAILS   "details.txt"

/* ==================== 结构体 ==================== */
typedef struct Account {
    char username[USERNAME_LEN];
    char password[PASSWORD_LEN];
    char name[NAME_LEN];
    char className[CLASS_LEN];
    char studentId[STUDENT_ID_LEN];
    char role;
    struct Account *next;
} Account;

typedef struct Question {
    char id[Q_ID_LEN];
    char content[Q_CONTENT_LEN];
    char optionA[OPTION_LEN];
    char optionB[OPTION_LEN];
    char optionC[OPTION_LEN];
    char optionD[OPTION_LEN];
    char answer;
    char category[CATEGORY_LEN];
    char difficulty[DIFFICULTY_LEN];
    char explanation[EXPLANATION_LEN];
    struct Question *next;
} Question;

typedef struct Score {
    char id[S_ID_LEN];
    char playerName[PLAYER_NAME_LEN];
    char source;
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
    char isCorrect;
    int score;
    struct AnswerDetail *next;
} AnswerDetail;

typedef struct QuizSystem {
    Account      *accountHead;
    Question     *questionHead;
    Score        *scoreHead;
    AnswerDetail *detailHead;
    int accountCount;
    int questionCount;
    int scoreCount;
    int detailCount;
    int  isLoggedIn;
    char loggedInName[NAME_LEN];
    char loggedInRole;
} QuizSystem;

/* ==================== 函数原型 ==================== */
void common_str_copy(char *dst, int dstSize, const char *src);
void common_trim_newline(char *s);

void ui_show_main_menu(void);
int  ui_read_int(const char *prompt);
void ui_read_string(const char *prompt, char *buf, int maxLen);
char ui_read_choice_abcd(const char *prompt);
void ui_print_header(const char *title);
void ui_pause(void);

Account *account_find_by_username(QuizSystem *sys, const char *username);
int      account_username_exists(QuizSystem *sys, const char *username);
Account *account_create(const char *username, const char *password,
                        const char *name, const char *className,
                        const char *studentId, char role);
int      account_add_tail(QuizSystem *sys, Account *a);
void     account_ensure_admin(QuizSystem *sys);
int      account_verify(QuizSystem *sys, const char *username, const char *password);
int      account_login(QuizSystem *sys, const char *username, const char *password);
void     account_logout(QuizSystem *sys);
int      account_is_logged_in(QuizSystem *sys);
int      account_is_admin(QuizSystem *sys);
int      admin_require_admin(QuizSystem *sys);
int      account_password_confirm(const char *first, const char *second);
int      account_change_password(QuizSystem *sys, const char *oldPwd, const char *newPwd);
void     account_read_password(char *buf, int maxLen);
void     account_free_all(QuizSystem *sys);
void     account_register_ui(QuizSystem *sys);
void     account_login_ui(QuizSystem *sys);
void     account_logout_ui(QuizSystem *sys);
void     account_change_password_ui(QuizSystem *sys);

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
void      question_add_ui(QuizSystem *sys);
void      question_view_ui(QuizSystem *sys);
void      question_query_ui(QuizSystem *sys);
void      question_update_ui(QuizSystem *sys);
void      question_delete_ui(QuizSystem *sys);
void      question_management_ui(QuizSystem *sys);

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
void quiz_start_practice_ui(QuizSystem *sys);

int  competition_require_login(QuizSystem *sys);
void competition_start_ui(QuizSystem *sys);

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
void   score_query_ui(QuizSystem *sys);
void   score_rank_ui(QuizSystem *sys);
void   score_clear_ui(QuizSystem *sys);

AnswerDetail *detail_create(const char *id, const char *scoreId,
                            const char *questionId, const char *content,
                            char userAnswer, char correctAnswer, char isCorrect, int score);
int      detail_add_tail(QuizSystem *sys, AnswerDetail *d);
void     detail_print_one(const AnswerDetail *d);
int      detail_query_by_name(QuizSystem *sys, const char *name);
int      detail_query_wrong_by_name(QuizSystem *sys, const char *name);
int      detail_count(QuizSystem *sys);
void     detail_free_all(QuizSystem *sys);
void     detail_query_ui(QuizSystem *sys);

int storage_load_all(QuizSystem *sys);
int storage_load_accounts(QuizSystem *sys, const char *path);
int storage_load_questions(QuizSystem *sys, const char *path);
int storage_load_scores(QuizSystem *sys, const char *path);
int storage_load_details(QuizSystem *sys, const char *path);
int storage_save_all(QuizSystem *sys);
int storage_save_accounts(QuizSystem *sys, const char *path);
int storage_save_questions(QuizSystem *sys, const char *path);
int storage_save_scores(QuizSystem *sys, const char *path);
int storage_save_details(QuizSystem *sys, const char *path);

void model_init(QuizSystem *sys);
void model_free(QuizSystem *sys);

void app_show_menu(void);
void app_dispatch(int choice, QuizSystem *sys);
void app_run(QuizSystem *sys);

/* ==================== 静态辅助函数 ==================== */
static void cut_field(char *dst, int dstSize, const char *line, int *offset, int width)
{
    int n = width;
    if (dstSize <= 0) return;
    if (n > dstSize - 1) n = dstSize - 1;
    if (n < 0) n = 0;
    if (*offset < 0) *offset = 0;
    strncpy(dst, line + *offset, (size_t)n);
    dst[n] = '\0';
    while (n > 0 && dst[n - 1] == ' ') { dst[n - 1] = '\0'; n--; }
    *offset += width;
}

static int cmp_score_desc(const void *pa, const void *pb)
{
    Score *a = *(Score * const *)pa;
    Score *b = *(Score * const *)pb;
    if (a->totalScore < b->totalScore) return 1;
    if (a->totalScore > b->totalScore) return -1;
    return 0;
}

static void next_question_id(QuizSystem *sys, char *buf, int bufSize)
{
    Question *p;
    int max = 0;
    long v;
    for (p = sys->questionHead; p != NULL; p = p->next) {
        if (p->id[0] == 'Q') {
            v = strtol(p->id + 1, NULL, 10);
            if (v > max) max = (int)v;
        }
    }
    snprintf(buf, bufSize, "Q%03d", max + 1);
}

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
            if (v > max) max = (int)v;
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
            if (v > max) max = (int)v;
        }
    }
    return max;
}

/* ==================== 公共辅助 ==================== */
void common_str_copy(char *dst, int dstSize, const char *src)
{
    int i;
    if (dst == NULL || dstSize <= 0) return;
    if (src == NULL) { dst[0] = '\0'; return; }
    for (i = 0; i < dstSize - 1 && src[i] != '\0'; i++) dst[i] = src[i];
    dst[i] = '\0';
}

void common_trim_newline(char *s)
{
    int n;
    if (s == NULL) return;
    n = (int)strlen(s);
    if (n > 0 && s[n - 1] == '\n') s[n - 1] = '\0';
}

/* ==================== UI ==================== */
void ui_show_main_menu(void)
{
    printf("\n========================================\n");
    printf("      环保知识问答竞赛  ·  主菜单\n");
    printf("========================================\n");
    printf("  1. 题库管理（仅管理员）\n");
    printf("  2. 开始练习\n");
    printf("  3. 账户注册\n");
    printf("  4. 账户登录 / 退出登录\n");
    printf("  5. 修改密码\n");
    printf("  6. 开始竞赛（需登录）\n");
    printf("  7. 成绩查询\n");
    printf("  8. 成绩排名\n");
    printf("  9. 明细查询\n");
    printf(" 10. 退出系统\n");
    printf("----------------------------------------\n");
}

int ui_read_int(const char *prompt)
{
    char buf[64];
    char *endp = NULL;
    long v;
    for (;;) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) == NULL) return 0;
        v = strtol(buf, &endp, 10);
        if (endp != buf && v >= 0 && v <= 2147483647L) return (int)v;
        printf("输入有误，请输入数字。\n");
    }
}

void ui_read_string(const char *prompt, char *buf, int maxLen)
{
    int i;
    printf("%s", prompt);
    if (fgets(buf, maxLen, stdin) == NULL) { buf[0] = '\0'; return; }
    i = (int)strlen(buf);
    if (i > 0 && buf[i - 1] == '\n') buf[i - 1] = '\0';
}

char ui_read_choice_abcd(const char *prompt)
{
    char buf[16];
    char c;
    for (;;) {
        printf("%s", prompt);
        if (fgets(buf, sizeof(buf), stdin) == NULL) continue;
        c = (char)toupper((unsigned char)buf[0]);
        if (c == 'A' || c == 'B' || c == 'C' || c == 'D') return c;
        printf("输入有误，请输入 A / B / C / D。\n");
    }
}

void ui_print_header(const char *title)
{
    printf("\n----- %s -----\n", title);
}

void ui_pause(void)
{
    printf("按回车键继续...");
    (void)getchar();
}

/* ==================== 账户模块 ==================== */
Account *account_find_by_username(QuizSystem *sys, const char *username)
{
    Account *p;
    if (sys == NULL || username == NULL) return NULL;
    for (p = sys->accountHead; p != NULL; p = p->next)
        if (strcmp(p->username, username) == 0) return p;
    return NULL;
}

int account_username_exists(QuizSystem *sys, const char *username)
{
    return account_find_by_username(sys, username) != NULL;
}

Account *account_create(const char *username, const char *password,
                        const char *name, const char *className,
                        const char *studentId, char role)
{
    Account *a = (Account *)malloc(sizeof(Account));
    if (a == NULL) return NULL;
    common_str_copy(a->username, USERNAME_LEN, username);
    common_str_copy(a->password, PASSWORD_LEN, password);
    common_str_copy(a->name, NAME_LEN, name);
    common_str_copy(a->className, CLASS_LEN, className);
    common_str_copy(a->studentId, STUDENT_ID_LEN, studentId);
    a->role = role;
    a->next = NULL;
    return a;
}

int account_add_tail(QuizSystem *sys, Account *a)
{
    Account *p;
    if (sys == NULL || a == NULL) return -1;
    a->next = NULL;
    if (sys->accountHead == NULL) {
        sys->accountHead = a;
    } else {
        for (p = sys->accountHead; p->next != NULL; p = p->next) { }
        p->next = a;
    }
    sys->accountCount++;
    return 0;
}

void account_ensure_admin(QuizSystem *sys)
{
    if (sys == NULL) return;
    if (!account_username_exists(sys, ADMIN_USERNAME))
        account_add_tail(sys, account_create(ADMIN_USERNAME, ADMIN_PASSWORD,
                                            ADMIN_NAME, "", "", ROLE_ADMIN));
}

int account_verify(QuizSystem *sys, const char *username, const char *password)
{
    Account *a;
    if (password == NULL) return 0;
    a = account_find_by_username(sys, username);
    if (a == NULL) return 0;
    return strcmp(a->password, password) == 0;
}

int account_login(QuizSystem *sys, const char *username, const char *password)
{
    Account *a;
    if (sys == NULL || !account_verify(sys, username, password)) return 0;
    a = account_find_by_username(sys, username);
    if (a == NULL) return 0;
    sys->isLoggedIn = 1;
    common_str_copy(sys->loggedInName, NAME_LEN, a->username);
    sys->loggedInRole = a->role;
    return 1;
}

void account_logout(QuizSystem *sys)
{
    if (sys == NULL) return;
    sys->isLoggedIn = 0;
    sys->loggedInName[0] = '\0';
    sys->loggedInRole = ROLE_USER;
}

int account_is_logged_in(QuizSystem *sys) { return sys != NULL && sys->isLoggedIn; }

int account_is_admin(QuizSystem *sys)
{
    return sys != NULL && sys->isLoggedIn && sys->loggedInRole == ROLE_ADMIN;
}

int admin_require_admin(QuizSystem *sys)
{
    if (!account_is_logged_in(sys)) { printf("请先以管理员身份登录。\n"); return 0; }
    if (!account_is_admin(sys)) { printf("仅管理员可执行此操作。\n"); return 0; }
    return 1;
}

int account_password_confirm(const char *first, const char *second)
{
    return first != NULL && second != NULL && strcmp(first, second) == 0;
}

int account_change_password(QuizSystem *sys, const char *oldPwd, const char *newPwd)
{
    Account *a;
    if (!account_is_logged_in(sys) || oldPwd == NULL || newPwd == NULL) return -1;
    a = account_find_by_username(sys, sys->loggedInName);
    if (a == NULL || strcmp(a->password, oldPwd) != 0) return -1;
    common_str_copy(a->password, PASSWORD_LEN, newPwd);
    return 0;
}

void account_read_password(char *buf, int maxLen)
{
    int i = 0;
    if (buf == NULL || maxLen <= 0) return;
    buf[0] = '\0';
#ifdef _WIN32
    {
        int ch;
        while (i < maxLen - 1) {
            ch = _getch();
            if (ch == 13 || ch == 10) break;
            if (ch == 8) { if (i > 0) { i--; printf("\b \b"); } continue; }
            if (ch == 0 || ch == 224) { (void)_getch(); continue; }
            buf[i++] = (char)ch;
            putchar('*');
        }
        buf[i] = '\0';
        if (i >= maxLen - 1) { do { ch = _getch(); } while (ch != 13 && ch != 10); }
        putchar('\n');
    }
#else
    ui_read_string("", buf, maxLen);
#endif
}

void account_free_all(QuizSystem *sys)
{
    Account *p, *next;
    if (sys == NULL) return;
    p = sys->accountHead;
    while (p != NULL) { next = p->next; free(p); p = next; }
    sys->accountHead = NULL;
    sys->accountCount = 0;
}

void account_register_ui(QuizSystem *sys)
{
    char username[USERNAME_LEN], pwd1[PASSWORD_LEN], pwd2[PASSWORD_LEN];
    char name[NAME_LEN], className[CLASS_LEN], studentId[STUDENT_ID_LEN];
    Account *a;
    ui_print_header("账户注册");
    ui_read_string("用户名: ", username, sizeof(username));
    if (username[0] == '\0') { printf("用户名不能为空。\n"); return; }
    if (account_username_exists(sys, username)) { printf("用户名已存在。\n"); return; }
    printf("密码: ");       account_read_password(pwd1, sizeof(pwd1));
    printf("确认密码: ");   account_read_password(pwd2, sizeof(pwd2));
    if (!account_password_confirm(pwd1, pwd2)) { printf("两次密码不一致。\n"); return; }
    ui_read_string("姓名: ", name, sizeof(name));
    ui_read_string("班级: ", className, sizeof(className));
    ui_read_string("学号: ", studentId, sizeof(studentId));
    a = account_create(username, pwd1, name, className, studentId, ROLE_USER);
    if (a == NULL || account_add_tail(sys, a) != 0) {
        printf("注册失败（内存不足）。\n"); free(a); return;
    }
    printf("注册成功！\n");
}

void account_login_ui(QuizSystem *sys)
{
    char username[USERNAME_LEN], pwd[PASSWORD_LEN];
    ui_print_header("账户登录");
    if (account_is_logged_in(sys)) {
        printf("当前已登录（%s），请先退出登录。\n", sys->loggedInName); return;
    }
    ui_read_string("用户名: ", username, sizeof(username));
    printf("密码: "); account_read_password(pwd, sizeof(pwd));
    if (account_login(sys, username, pwd))
        printf("登录成功！欢迎，%s。\n", sys->loggedInName);
    else
        printf("用户名或密码错误。\n");
}

void account_logout_ui(QuizSystem *sys)
{
    ui_print_header("退出登录");
    if (!account_is_logged_in(sys)) { printf("当前未登录。\n"); return; }
    account_logout(sys);
    printf("已退出登录。\n");
}

void account_change_password_ui(QuizSystem *sys)
{
    char oldPwd[PASSWORD_LEN], new1[PASSWORD_LEN], new2[PASSWORD_LEN];
    ui_print_header("修改密码");
    if (!account_is_logged_in(sys)) { printf("请先登录。\n"); return; }
    printf("原密码: ");     account_read_password(oldPwd, sizeof(oldPwd));
    printf("新密码: ");     account_read_password(new1, sizeof(new1));
    printf("确认新密码: "); account_read_password(new2, sizeof(new2));
    if (!account_password_confirm(new1, new2)) { printf("两次新密码不一致。\n"); return; }
    if (account_change_password(sys, oldPwd, new1) == 0)
        printf("密码修改成功。\n");
    else
        printf("原密码错误，修改失败。\n");
}

/* ==================== 题库模块 ==================== */
Question *question_create(const char *id, const char *content,
                          const char *a, const char *b, const char *c, const char *d,
                          char answer, const char *category, const char *difficulty,
                          const char *explanation)
{
    Question *q = (Question *)malloc(sizeof(Question));
    if (q == NULL) return NULL;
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

int question_add_tail(QuizSystem *sys, Question *q)
{
    Question *p;
    if (sys == NULL || q == NULL) return -1;
    q->next = NULL;
    if (sys->questionHead == NULL) sys->questionHead = q;
    else { for (p = sys->questionHead; p->next != NULL; p = p->next) { } p->next = q; }
    sys->questionCount++;
    return 0;
}

Question *question_find_by_id(QuizSystem *sys, const char *id)
{
    Question *p;
    if (sys == NULL || id == NULL) return NULL;
    for (p = sys->questionHead; p != NULL; p = p->next)
        if (strcmp(p->id, id) == 0) return p;
    return NULL;
}

int question_update(Question *q, const Question *newInfo)
{
    if (q == NULL || newInfo == NULL) return -1;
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

int question_delete_by_id(QuizSystem *sys, const char *id)
{
    Question *p, *prev = NULL;
    if (sys == NULL || id == NULL) return -1;
    for (p = sys->questionHead; p != NULL; prev = p, p = p->next) {
        if (strcmp(p->id, id) == 0) {
            if (prev == NULL) sys->questionHead = p->next;
            else prev->next = p->next;
            free(p); sys->questionCount--; return 0;
        }
    }
    return -1;
}

void question_print_one(const Question *q)
{
    if (q == NULL) return;
    printf("\n[题号 %s] 分类: %s | 难度: %s\n", q->id, q->category, q->difficulty);
    printf("题目: %s\n", q->content);
    printf("  A. %s\n", q->optionA);
    printf("  B. %s\n", q->optionB);
    printf("  C. %s\n", q->optionC);
    printf("  D. %s\n", q->optionD);
    printf("正确答案: %c\n", q->answer);
    printf("解析: %s\n", q->explanation);
}

void question_print_all(QuizSystem *sys)
{
    Question *p;
    if (sys == NULL) return;
    if (sys->questionHead == NULL) { printf("题库为空。\n"); return; }
    for (p = sys->questionHead; p != NULL; p = p->next) question_print_one(p);
    printf("\n共 %d 道题。\n", sys->questionCount);
}

int question_query(QuizSystem *sys, const char *keyword)
{
    Question *p;
    int count = 0;
    if (sys == NULL || keyword == NULL || keyword[0] == '\0') return 0;
    for (p = sys->questionHead; p != NULL; p = p->next) {
        if (strstr(p->id, keyword) != NULL || strstr(p->category, keyword) != NULL ||
            strstr(p->content, keyword) != NULL) { question_print_one(p); count++; }
    }
    printf("\n找到 %d 道匹配的题目。\n", count);
    return count;
}

int question_count(QuizSystem *sys) { return sys == NULL ? 0 : sys->questionCount; }

void question_free_all(QuizSystem *sys)
{
    Question *p, *next;
    if (sys == NULL) return;
    p = sys->questionHead;
    while (p != NULL) { next = p->next; free(p); p = next; }
    sys->questionHead = NULL;
    sys->questionCount = 0;
}

void question_add_ui(QuizSystem *sys)
{
    char id[Q_ID_LEN], content[Q_CONTENT_LEN], a[OPTION_LEN], b[OPTION_LEN];
    char c[OPTION_LEN], d[OPTION_LEN], category[CATEGORY_LEN];
    char difficulty[DIFFICULTY_LEN], explanation[EXPLANATION_LEN], answer;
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
        printf("添加失败（内存不足）。\n"); free(q); return;
    }
    printf("添加成功，题号 %s。\n", id);
}

void question_view_ui(QuizSystem *sys)
{
    ui_print_header("查看题库");
    question_print_all(sys);
}

void question_query_ui(QuizSystem *sys)
{
    char keyword[Q_CONTENT_LEN];
    ui_print_header("查询题目");
    ui_read_string("输入题号 / 分类 / 内容关键字: ", keyword, sizeof(keyword));
    question_query(sys, keyword);
}

void question_update_ui(QuizSystem *sys)
{
    char id[Q_ID_LEN];
    Question *old;
    Question newInfo;
    ui_print_header("修改题目");
    ui_read_string("要修改的题号: ", id, sizeof(id));
    old = question_find_by_id(sys, id);
    if (old == NULL) { printf("未找到题号 %s。\n", id); return; }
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
    if (question_update(old, &newInfo) == 0) printf("修改成功。\n");
    else printf("修改失败。\n");
}

void question_delete_ui(QuizSystem *sys)
{
    char id[Q_ID_LEN], confirm[Q_ID_LEN];
    ui_print_header("删除题目");
    ui_read_string("要删除的题号: ", id, sizeof(id));
    if (question_find_by_id(sys, id) == NULL) { printf("未找到题号 %s。\n", id); return; }
    ui_read_string("请再次输入题号以确认删除: ", confirm, sizeof(confirm));
    if (strcmp(id, confirm) != 0) { printf("两次输入不一致，取消删除。\n"); return; }
    if (question_delete_by_id(sys, id) == 0) printf("删除成功。\n");
    else printf("删除失败。\n");
}

void question_management_ui(QuizSystem *sys)
{
    int choice;
    if (!admin_require_admin(sys)) return;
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

/* ==================== 答题模块 ==================== */
int quiz_can_start(QuizSystem *sys)
{
    if (sys == NULL || sys->questionCount < QUESTION_COUNT) {
        printf("题库题目不足，至少需要 %d 道题（当前 %d 道）。\n",
               QUESTION_COUNT, sys == NULL ? 0 : sys->questionCount);
        return 0;
    }
    return 1;
}

int quiz_draw_questions(QuizSystem *sys, Question *selected[QUESTION_COUNT])
{
    static int seeded = 0;
    Question **pool, *p, *tmp;
    int n, i, j;
    if (sys == NULL || selected == NULL || sys->questionCount < QUESTION_COUNT) return -1;
    n = sys->questionCount;
    pool = (Question **)malloc((size_t)n * sizeof(Question *));
    if (pool == NULL) return -1;
    i = 0;
    for (p = sys->questionHead; p != NULL && i < n; p = p->next) pool[i++] = p;
    if (!seeded) { srand((unsigned int)time(NULL)); seeded = 1; }
    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        tmp = pool[i]; pool[i] = pool[j]; pool[j] = tmp;
    }
    for (i = 0; i < QUESTION_COUNT; i++) selected[i] = pool[i];
    free(pool);
    return QUESTION_COUNT;
}

char quiz_read_answer(void)
{
    char buf[16], c;
    for (;;) {
        printf("你的答案 (A/B/C/D): ");
        if (fgets(buf, sizeof(buf), stdin) == NULL) continue;
        c = (char)toupper((unsigned char)buf[0]);
        if (c == 'A' || c == 'B' || c == 'C' || c == 'D') return c;
        printf("输入有误，请输入 A / B / C / D。\n");
    }
}

int quiz_calc_score(char answers[QUESTION_COUNT], Question *selected[QUESTION_COUNT], int *correctCount)
{
    int i, correct = 0, total = 0;
    for (i = 0; i < QUESTION_COUNT; i++) {
        if (answers[i] == selected[i]->answer) { correct++; total += SCORE_PER_QUESTION; }
    }
    if (correctCount != NULL) *correctCount = correct;
    return total;
}

void quiz_publish_result(Question *selected[QUESTION_COUNT], char answers[QUESTION_COUNT],
                         int totalScore, int correctCount)
{
    int i;
    ui_print_header("答题结果");
    for (i = 0; i < QUESTION_COUNT; i++) {
        printf("\n第 %d 题: %s\n", i + 1, selected[i]->content);
        printf("你的答案: %c | 正确答案: %c | %s\n", answers[i], selected[i]->answer,
               answers[i] == selected[i]->answer ? "正确" : "错误");
        printf("解析: %s\n", selected[i]->explanation);
    }
    printf("\n总得分: %d\n", totalScore);
    quiz_show_accuracy(correctCount);
}

void quiz_show_accuracy(int correctCount)
{
    printf("答对 %d / %d 题，正确率 %d%%。\n",
           correctCount, QUESTION_COUNT, correctCount * 100 / QUESTION_COUNT);
}

int quiz_save_result(QuizSystem *sys, const char *playerName, char source,
                     Question *selected[QUESTION_COUNT], char answers[QUESTION_COUNT],
                     int correctCount, int totalScore)
{
    char scoreId[S_ID_LEN], detailId[D_ID_LEN], timeBuf[TIME_LEN];
    time_t t;
    struct tm *tm;
    Score *s;
    AnswerDetail *d;
    int i;
    t = time(NULL);
    tm = localtime(&t);
    if (tm != NULL) strftime(timeBuf, sizeof(timeBuf), "%Y-%m-%d %H:%M:%S", tm);
    else common_str_copy(timeBuf, TIME_LEN, "");
    next_id(scoreId, sizeof(scoreId), 'S', score_max_num(sys));
    s = score_create(scoreId, playerName, source, QUESTION_COUNT, correctCount, totalScore, timeBuf);
    if (s == NULL || score_add_tail(sys, s) != 0) { free(s); return -1; }
    for (i = 0; i < QUESTION_COUNT; i++) {
        next_id(detailId, sizeof(detailId), 'D', detail_max_num(sys));
        d = detail_create(detailId, scoreId, selected[i]->id, selected[i]->content,
                          answers[i], selected[i]->answer,
                          answers[i] == selected[i]->answer ? 'Y' : 'N',
                          answers[i] == selected[i]->answer ? SCORE_PER_QUESTION : 0);
        if (d == NULL || detail_add_tail(sys, d) != 0) { free(d); return -1; }
    }
    return 0;
}

int quiz_run(QuizSystem *sys, const char *playerName, char source)
{
    Question *selected[QUESTION_COUNT];
    char answers[QUESTION_COUNT];
    int correct = 0, total, i;
    if (!quiz_can_start(sys)) return -1;
    if (quiz_draw_questions(sys, selected) != QUESTION_COUNT) {
        printf("抽题失败。\n"); return -1;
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
        printf("成绩保存失败。\n"); return -1;
    }
    printf("成绩与答题明细已保存。\n");
    return 0;
}

void quiz_start_practice_ui(QuizSystem *sys)
{
    char name[PLAYER_NAME_LEN];
    ui_print_header("开始练习");
    ui_read_string("请输入姓名: ", name, sizeof(name));
    if (name[0] == '\0') common_str_copy(name, PLAYER_NAME_LEN, "匿名");
    (void)quiz_run(sys, name, SOURCE_PRACTICE);
}

/* ==================== 竞赛模块 ==================== */
int competition_require_login(QuizSystem *sys)
{
    if (!account_is_logged_in(sys)) { printf("参加竞赛前请先登录。\n"); return 0; }
    return 1;
}

void competition_start_ui(QuizSystem *sys)
{
    if (!competition_require_login(sys)) return;
    (void)quiz_run(sys, sys->loggedInName, SOURCE_COMPETITION);
}

/* ==================== 成绩模块 ==================== */
Score *score_create(const char *id, const char *playerName, char source,
                    int total, int correct, int totalScore, const char *time)
{
    Score *s = (Score *)malloc(sizeof(Score));
    if (s == NULL) return NULL;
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

int score_add_tail(QuizSystem *sys, Score *s)
{
    Score *p;
    if (sys == NULL || s == NULL) return -1;
    s->next = NULL;
    if (sys->scoreHead == NULL) sys->scoreHead = s;
    else { for (p = sys->scoreHead; p->next != NULL; p = p->next) { } p->next = s; }
    sys->scoreCount++;
    return 0;
}

Score *score_find_by_id(QuizSystem *sys, const char *id)
{
    Score *p;
    if (sys == NULL || id == NULL) return NULL;
    for (p = sys->scoreHead; p != NULL; p = p->next)
        if (strcmp(p->id, id) == 0) return p;
    return NULL;
}

void score_print_one(const Score *s)
{
    const char *label;
    if (s == NULL) return;
    label = (s->source == SOURCE_PRACTICE) ? "练习" : "竞赛";
    printf("[%s] 记录 %s | 姓名: %s | 答对 %d/%d | 得分 %d | 时间: %s\n",
           label, s->id, s->playerName, s->correctCount, s->totalQuestions,
           s->totalScore, s->time);
}

void score_print_by_source(QuizSystem *sys, char source)
{
    Score *p;
    int count = 0;
    if (sys == NULL) return;
    for (p = sys->scoreHead; p != NULL; p = p->next) {
        if (p->source == source) { score_print_one(p); count++; }
    }
    if (count == 0) printf("暂无%s成绩记录。\n", source == SOURCE_PRACTICE ? "练习" : "竞赛");
    else printf("共 %d 条记录。\n", count);
}

void score_rank_by_source(QuizSystem *sys, char source)
{
    Score **arr, *p;
    int n = 0, i, rank = 0, prevScore = -1, havePrev = 0;
    if (sys == NULL) return;
    for (p = sys->scoreHead; p != NULL; p = p->next) if (p->source == source) n++;
    if (n == 0) {
        printf("暂无%s成绩，无法排名。\n", source == SOURCE_PRACTICE ? "练习" : "竞赛");
        return;
    }
    arr = (Score **)malloc((size_t)n * sizeof(Score *));
    if (arr == NULL) { printf("排名失败（内存不足）。\n"); return; }
    i = 0;
    for (p = sys->scoreHead; p != NULL && i < n; p = p->next)
        if (p->source == source) arr[i++] = p;
    qsort(arr, (size_t)n, sizeof(Score *), cmp_score_desc);
    printf("\n----- %s成绩排名 -----\n", source == SOURCE_PRACTICE ? "练习" : "竞赛");
    for (i = 0; i < n; i++) {
        if (!havePrev || arr[i]->totalScore != prevScore) {
            rank = i + 1; prevScore = arr[i]->totalScore; havePrev = 1;
        }
        printf("第 %d 名 | %s | 得分 %d | 答对 %d/%d | %s\n",
               rank, arr[i]->playerName, arr[i]->totalScore,
               arr[i]->correctCount, arr[i]->totalQuestions, arr[i]->time);
    }
    free(arr);
}

void score_clear_all(QuizSystem *sys)
{
    Score *p, *next;
    if (sys == NULL) return;
    p = sys->scoreHead;
    while (p != NULL) { next = p->next; free(p); p = next; }
    sys->scoreHead = NULL;
    sys->scoreCount = 0;
}

int score_count(QuizSystem *sys) { return sys == NULL ? 0 : sys->scoreCount; }
void score_free_all(QuizSystem *sys) { score_clear_all(sys); }

void score_query_ui(QuizSystem *sys)
{
    int choice;
    ui_print_header("成绩查询");
    printf("  1. 练习成绩\n");
    printf("  2. 竞赛成绩\n");
    choice = ui_read_int("请选择: ");
    if (choice == 1) score_print_by_source(sys, SOURCE_PRACTICE);
    else if (choice == 2) score_print_by_source(sys, SOURCE_COMPETITION);
    else printf("输入有误。\n");
}

void score_rank_ui(QuizSystem *sys)
{
    int choice;
    ui_print_header("成绩排名");
    printf("  1. 练习成绩\n");
    printf("  2. 竞赛成绩\n");
    choice = ui_read_int("请选择: ");
    if (choice == 1) score_rank_by_source(sys, SOURCE_PRACTICE);
    else if (choice == 2) score_rank_by_source(sys, SOURCE_COMPETITION);
    else printf("输入有误。\n");
}

void score_clear_ui(QuizSystem *sys)
{
    char confirm[8];
    ui_print_header("清空成绩");
    printf("此操作将删除全部成绩记录，且不可恢复。\n");
    ui_read_string("再次输入 yes 确认: ", confirm, sizeof(confirm));
    if (strcmp(confirm, "yes") != 0) { printf("已取消。\n"); return; }
    score_clear_all(sys);
    printf("成绩已清空。\n");
}

/* ==================== 明细模块 ==================== */
AnswerDetail *detail_create(const char *id, const char *scoreId,
                            const char *questionId, const char *content,
                            char userAnswer, char correctAnswer, char isCorrect, int score)
{
    AnswerDetail *d = (AnswerDetail *)malloc(sizeof(AnswerDetail));
    if (d == NULL) return NULL;
    common_str_copy(d->id, D_ID_LEN, id);
    common_str_copy(d->scoreId, S_ID_LEN, scoreId);
    common_str_copy(d->questionId, Q_ID_LEN, questionId);
    common_str_copy(d->content, Q_CONTENT_LEN, content);
    d->userAnswer = userAnswer;
    d->correctAnswer = correctAnswer;
    d->isCorrect = isCorrect;
    d->score = score;
    d->next = NULL;
    return d;
}

int detail_add_tail(QuizSystem *sys, AnswerDetail *d)
{
    AnswerDetail *p;
    if (sys == NULL || d == NULL) return -1;
    d->next = NULL;
    if (sys->detailHead == NULL) sys->detailHead = d;
    else { for (p = sys->detailHead; p->next != NULL; p = p->next) { } p->next = d; }
    sys->detailCount++;
    return 0;
}

void detail_print_one(const AnswerDetail *d)
{
    if (d == NULL) return;
    printf("  [题 %s] %s\n", d->questionId, d->content);
    printf("    你的答案: %c | 正确答案: %c | %s | 得分 %d\n",
           d->userAnswer, d->correctAnswer,
           d->isCorrect == 'Y' ? "正确" : "错误", d->score);
}

int detail_query_by_name(QuizSystem *sys, const char *name)
{
    Score *s;
    AnswerDetail *d;
    int total = 0, inGroup;
    if (sys == NULL || name == NULL) return 0;
    for (s = sys->scoreHead; s != NULL; s = s->next) {
        if (strcmp(s->playerName, name) != 0) continue;
        inGroup = 0;
        for (d = sys->detailHead; d != NULL; d = d->next) {
            if (strcmp(d->scoreId, s->id) == 0) {
                if (!inGroup) {
                    printf("\n记录 %s（%s，得分 %d，%s）\n", s->id, s->time, s->totalScore,
                           s->source == SOURCE_PRACTICE ? "练习" : "竞赛");
                    inGroup = 1;
                }
                detail_print_one(d);
                total++;
            }
        }
    }
    printf("\n共 %d 条答题明细。\n", total);
    return total;
}

int detail_query_wrong_by_name(QuizSystem *sys, const char *name)
{
    Score *s;
    AnswerDetail *d;
    Question *q;
    int total = 0, inGroup;
    if (sys == NULL || name == NULL) return 0;
    for (s = sys->scoreHead; s != NULL; s = s->next) {
        if (strcmp(s->playerName, name) != 0) continue;
        inGroup = 0;
        for (d = sys->detailHead; d != NULL; d = d->next) {
            if (strcmp(d->scoreId, s->id) != 0 || d->isCorrect != 'N') continue;
            if (!inGroup) {
                printf("\n记录 %s（%s，得分 %d）\n", s->id, s->time, s->totalScore);
                inGroup = 1;
            }
            printf("  [题 %s] %s\n", d->questionId, d->content);
            printf("    你的答案: %c | 正确答案: %c\n", d->userAnswer, d->correctAnswer);
            q = question_find_by_id(sys, d->questionId);
            printf("    解析: %s\n", q == NULL ? "（无解析）" : q->explanation);
            total++;
        }
    }
    printf("\n共 %d 道错题。\n", total);
    return total;
}

int detail_count(QuizSystem *sys) { return sys == NULL ? 0 : sys->detailCount; }

void detail_free_all(QuizSystem *sys)
{
    AnswerDetail *p, *next;
    if (sys == NULL) return;
    p = sys->detailHead;
    while (p != NULL) { next = p->next; free(p); p = next; }
    sys->detailHead = NULL;
    sys->detailCount = 0;
}

void detail_query_ui(QuizSystem *sys)
{
    char name[PLAYER_NAME_LEN];
    int choice;
    ui_print_header("明细查询");
    ui_read_string("请输入姓名: ", name, sizeof(name));
    if (name[0] == '\0') { printf("姓名不能为空。\n"); return; }
    printf("  1. 全部答题明细\n");
    printf("  2. 仅错题回顾\n");
    choice = ui_read_int("请选择: ");
    if (choice == 1) detail_query_by_name(sys, name);
    else if (choice == 2) detail_query_wrong_by_name(sys, name);
    else printf("输入有误。\n");
}

/* ==================== 存储模块 ==================== */
#define LINE_BUF 1024

int storage_load_all(QuizSystem *sys)
{
    storage_load_accounts(sys, FILE_ACCOUNTS);
    storage_load_questions(sys, FILE_QUESTIONS);
    storage_load_scores(sys, FILE_SCORES);
    storage_load_details(sys, FILE_DETAILS);
    return 0;
}

int storage_load_accounts(QuizSystem *sys, const char *path)
{
    FILE *f;
    char line[LINE_BUF], username[USERNAME_LEN], password[PASSWORD_LEN];
    char name[NAME_LEN], className[CLASS_LEN], studentId[STUDENT_ID_LEN], role[8];
    Account *a;
    int off;
    if (sys == NULL || path == NULL) return -1;
    f = fopen(path, "r");
    if (f == NULL) return -1;
    while (1) {
        memset(line, 0, sizeof(line));
        if (fgets(line, sizeof(line), f) == NULL) break;
        common_trim_newline(line);
        if (line[0] == '\0') continue;
        off = 0;
        cut_field(username, sizeof(username), line, &off, 20);
        cut_field(password, sizeof(password), line, &off, 20);
        cut_field(name, sizeof(name), line, &off, 20);
        cut_field(className, sizeof(className), line, &off, 30);
        cut_field(studentId, sizeof(studentId), line, &off, 20);
        cut_field(role, sizeof(role), line, &off, 2);
        a = account_create(username, password, name, className, studentId, role[0]);
        if (a != NULL) (void)account_add_tail(sys, a);
    }
    fclose(f);
    return 0;
}

int storage_load_questions(QuizSystem *sys, const char *path)
{
    FILE *f;
    char line[LINE_BUF], id[Q_ID_LEN], content[Q_CONTENT_LEN];
    char a[OPTION_LEN], b[OPTION_LEN], c[OPTION_LEN], d[OPTION_LEN], answer[8];
    char category[CATEGORY_LEN], difficulty[DIFFICULTY_LEN], explanation[EXPLANATION_LEN];
    Question *q;
    int off;
    if (sys == NULL || path == NULL) return -1;
    f = fopen(path, "r");
    if (f == NULL) return -1;
    while (1) {
        memset(line, 0, sizeof(line));
        if (fgets(line, sizeof(line), f) == NULL) break;
        common_trim_newline(line);
        if (line[0] == '\0') continue;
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
        q = question_create(id, content, a, b, c, d, answer[0], category, difficulty, explanation);
        if (q != NULL) (void)question_add_tail(sys, q);
    }
    fclose(f);
    return 0;
}

int storage_load_scores(QuizSystem *sys, const char *path)
{
    FILE *f;
    char line[LINE_BUF], id[S_ID_LEN], playerName[PLAYER_NAME_LEN], source[8];
    char total[16], correct[16], score[16], time[TIME_LEN];
    Score *s;
    int off;
    if (sys == NULL || path == NULL) return -1;
    f = fopen(path, "r");
    if (f == NULL) return -1;
    while (1) {
        memset(line, 0, sizeof(line));
        if (fgets(line, sizeof(line), f) == NULL) break;
        common_trim_newline(line);
        if (line[0] == '\0') continue;
        off = 0;
        cut_field(id, sizeof(id), line, &off, 12);
        cut_field(playerName, sizeof(playerName), line, &off, 20);
        cut_field(source, sizeof(source), line, &off, 2);
        cut_field(total, sizeof(total), line, &off, 6);
        cut_field(correct, sizeof(correct), line, &off, 6);
        cut_field(score, sizeof(score), line, &off, 6);
        cut_field(time, sizeof(time), line, &off, 30);
        s = score_create(id, playerName, source[0], atoi(total), atoi(correct), atoi(score), time);
        if (s != NULL) (void)score_add_tail(sys, s);
    }
    fclose(f);
    return 0;
}

int storage_load_details(QuizSystem *sys, const char *path)
{
    FILE *f;
    char line[LINE_BUF], id[D_ID_LEN], scoreId[S_ID_LEN], questionId[Q_ID_LEN];
    char content[Q_CONTENT_LEN], userAnswer[8], correctAnswer[8], isCorrect[8], score[16];
    AnswerDetail *d;
    int off;
    if (sys == NULL || path == NULL) return -1;
    f = fopen(path, "r");
    if (f == NULL) return -1;
    while (1) {
        memset(line, 0, sizeof(line));
        if (fgets(line, sizeof(line), f) == NULL) break;
        common_trim_newline(line);
        if (line[0] == '\0') continue;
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
        if (d != NULL) (void)detail_add_tail(sys, d);
    }
    fclose(f);
    return 0;
}

int storage_save_all(QuizSystem *sys)
{
    int ok = 0;
    if (storage_save_accounts(sys, FILE_ACCOUNTS) == 0) ok++;
    if (storage_save_questions(sys, FILE_QUESTIONS) == 0) ok++;
    if (storage_save_scores(sys, FILE_SCORES) == 0) ok++;
    if (storage_save_details(sys, FILE_DETAILS) == 0) ok++;
    return ok == 4 ? 0 : -1;
}

int storage_save_accounts(QuizSystem *sys, const char *path)
{
    FILE *f;
    Account *p;
    if (sys == NULL || path == NULL) return -1;
    f = fopen(path, "w");
    if (f == NULL) return -1;
    for (p = sys->accountHead; p != NULL; p = p->next)
        fprintf(f, "%-20s%-20s%-20s%-30s%-20s%-2c\n",
                p->username, p->password, p->name, p->className, p->studentId, p->role);
    fclose(f);
    return 0;
}

int storage_save_questions(QuizSystem *sys, const char *path)
{
    FILE *f;
    Question *q;
    if (sys == NULL || path == NULL) return -1;
    f = fopen(path, "w");
    if (f == NULL) return -1;
    for (q = sys->questionHead; q != NULL; q = q->next)
        fprintf(f, "%-12s%-100s%-50s%-50s%-50s%-50s%-2c%-20s%-10s%-100s\n",
                q->id, q->content, q->optionA, q->optionB, q->optionC,
                q->optionD, q->answer, q->category, q->difficulty, q->explanation);
    fclose(f);
    return 0;
}

int storage_save_scores(QuizSystem *sys, const char *path)
{
    FILE *f;
    Score *s;
    if (sys == NULL || path == NULL) return -1;
    f = fopen(path, "w");
    if (f == NULL) return -1;
    for (s = sys->scoreHead; s != NULL; s = s->next)
        fprintf(f, "%-12s%-20s%-2c%-6d%-6d%-6d%-30s\n",
                s->id, s->playerName, s->source, s->totalQuestions,
                s->correctCount, s->totalScore, s->time);
    fclose(f);
    return 0;
}

int storage_save_details(QuizSystem *sys, const char *path)
{
    FILE *f;
    AnswerDetail *d;
    if (sys == NULL || path == NULL) return -1;
    f = fopen(path, "w");
    if (f == NULL) return -1;
    for (d = sys->detailHead; d != NULL; d = d->next)
        fprintf(f, "%-12s%-12s%-12s%-100s%-2c%-2c%-2c%-6d\n",
                d->id, d->scoreId, d->questionId, d->content,
                d->userAnswer, d->correctAnswer, d->isCorrect, d->score);
    fclose(f);
    return 0;
}

/* ==================== 模型 ==================== */
void model_init(QuizSystem *sys)
{
    if (sys == NULL) return;
    sys->accountHead = NULL; sys->questionHead = NULL;
    sys->scoreHead = NULL;   sys->detailHead = NULL;
    sys->accountCount = 0;   sys->questionCount = 0;
    sys->scoreCount = 0;     sys->detailCount = 0;
    sys->isLoggedIn = 0;
    sys->loggedInName[0] = '\0';
    sys->loggedInRole = ROLE_USER;
}

void model_free(QuizSystem *sys)
{
    if (sys == NULL) return;
    account_free_all(sys);
    question_free_all(sys);
    score_free_all(sys);
    detail_free_all(sys);
}

/* ==================== 主程序 ==================== */
void app_show_menu(void)
{
    ui_show_main_menu();
}

void app_dispatch(int choice, QuizSystem *sys)
{
    int sub;
    switch (choice) {
    case 1: question_management_ui(sys); break;
    case 2: quiz_start_practice_ui(sys); break;
    case 3: account_register_ui(sys);    break;
    case 4:
        ui_print_header("账户登录 / 退出登录");
        printf("  1. 登录\n");
        printf("  2. 退出登录\n");
        printf("  0. 返回主菜单\n");
        sub = ui_read_int("请选择: ");
        if (sub == 1) account_login_ui(sys);
        else if (sub == 2) account_logout_ui(sys);
        else if (sub != 0) printf("输入有误，请重试。\n");
        break;
    case 5: account_change_password_ui(sys); break;
    case 6: competition_start_ui(sys);       break;
    case 7: score_query_ui(sys);             break;
    case 8: score_rank_ui(sys);              break;
    case 9: detail_query_ui(sys);            break;
    case 10: break;
    default: printf("输入有误，请重试。\n"); break;
    }
}

void app_run(QuizSystem *sys)
{
    int choice;
    for (;;) {
        app_show_menu();
        choice = ui_read_int("Select: ");
        if (choice == 10) break;
        app_dispatch(choice, sys);
    }
}

/* CSV 导入的内置题库（30 题），题库为空时自动载入。 */
static void seed_builtin_questions(QuizSystem *sys)
{
    static const char *rows[][8] = {
        {"1001", "中国的植树节是每年的哪一天？", "3月12日", "4月22日", "6月5日", "9月10日", "A", "环保节日"},
        {"1002", "世界环境日是每年的哪一天？", "4月22日", "5月31日", "6月5日", "9月16日", "C", "环保节日"},
        {"1003", "世界地球日是每年的哪一天？", "3月21日", "4月22日", "6月5日", "10月1日", "B", "环保节日"},
        {"1004", "废电池在垃圾分类中属于哪一类？", "可回收物", "有害垃圾", "厨余垃圾", "其他垃圾", "B", "垃圾分类"},
        {"1005", "“白色污染”通常指的是什么？", "塑料废弃物污染", "白色粉尘污染", "纸张污染", "噪声污染", "A", "环境污染"},
        {"1006", "造成温室效应的主要气体是？", "氧气", "二氧化碳", "氮气", "氢气", "B", "气候变化"},
        {"1007", "酸雨形成的主要原因是大气中含有较多的？", "二氧化碳", "二氧化硫", "一氧化碳", "甲烷", "B", "环境污染"},
        {"1008", "破坏臭氧层的主要物质是？", "二氧化碳", "二氧化硫", "氟利昂", "氮气", "C", "环境污染"},
        {"1009", "下列垃圾中属于可回收物的是？", "废纸", "果皮", "废电池", "用过的餐巾纸", "A", "垃圾分类"},
        {"1010", "下列垃圾中属于厨余垃圾的是？", "旧衣服", "塑料瓶", "废旧灯管", "剩饭剩菜", "D", "垃圾分类"},
        {"1011", "我国的“限塑令”主要针对的是？", "保鲜膜", "塑料袋", "塑料玩具", "所有塑料制品", "B", "绿色生活"},
        {"1012", "下列做法中不符合节约用水要求的是？", "一水多用", "随手关水龙头", "使用节水器具", "开着水龙头洗碗", "D", "水资源"},
        {"1013", "世界水日是每年的哪一天？", "3月22日", "4月22日", "6月5日", "12月1日", "A", "环保节日"},
        {"1014", "我国水资源的分布特点是？", "东少西多", "北多南少", "南多北少", "均匀分布", "C", "水资源"},
        {"1015", "PM2.5指的是大气中的？", "粗颗粒物", "细颗粒物", "可吸入颗粒物", "有害气体", "B", "空气污染"},
        {"1016", "雾霾天气的主要污染物是？", "二氧化碳", "细颗粒物", "氧气", "氮气", "B", "空气污染"},
        {"1017", "下列能源中属于可再生能源的是？", "太阳能", "煤炭", "石油", "天然气", "A", "能源"},
        {"1018", "新能源汽车相比燃油汽车的主要优势是？", "速度更快", "价格更低", "减少尾气排放", "无需保养", "C", "能源"},
        {"1019", "森林常被誉为什么？", "地球之肺", "地球之肾", "地球之心", "地球之血", "A", "生态保护"},
        {"1020", "湿地常被誉为什么？", "地球之肺", "地球之肾", "天然水库", "绿色屏障", "B", "生态保护"},
        {"1021", "生物多样性通常不包括下列哪个层次？", "基因多样性", "物种多样性", "生态系统多样性", "细胞多样性", "D", "生态保护"},
        {"1022", "噪声污染属于下列哪类污染？", "物理污染", "化学污染", "生物污染", "辐射污染", "A", "环境污染"},
        {"1023", "绿色食品指的是？", "绿色的蔬菜", "无污染、安全、优质的食品", "进口食品", "野生食品", "B", "绿色生活"},
        {"1024", "“光盘行动”倡导的是？", "收集光盘", "跟随潮流", "节约粮食", "使用光盘", "C", "绿色生活"},
        {"1025", "可持续发展的含义是？", "只顾经济发展", "既满足当代需求，又不损害后代满足其需求的能力", "停止一切开发", "先污染后治理", "B", "可持续发展"},
        {"1026", "下列做法符合低碳生活理念的是？", "乘坐公共交通工具", "开私家车出行", "长时间开空调", "大量使用一次性用品", "A", "低碳生活"},
        {"1027", "太阳能属于？", "不可再生能源", "可再生能源", "化石能源", "二次能源", "B", "能源"},
        {"1028", "生活垃圾分类有利于？", "资源回收利用", "增加垃圾总量", "提高处理成本", "没有任何作用", "A", "垃圾分类"},
        {"1029", "废旧电池可以随意丢弃。", "正确", "错误", "—", "—", "B", "垃圾分类"},
        {"1030", "植树造林有助于吸收二氧化碳。", "正确", "错误", "—", "—", "A", "生态保护"}
    };
    int i;
    Question *q;
    for (i = 0; i < (int)(sizeof(rows) / sizeof(rows[0])); i++) {
        q = question_create(rows[i][0], rows[i][1], rows[i][2], rows[i][3],
                            rows[i][4], rows[i][5], rows[i][6][0],
                            rows[i][7], "", "（暂无解析）");
        if (q != NULL) (void)question_add_tail(sys, q);
    }
}

int main(void)
{
    QuizSystem sys;
#ifdef _WIN32
    SetConsoleOutputCP(65001);   /* 让 Windows 控制台按 UTF-8 显示中文 */
    SetConsoleCP(65001);
#endif
    model_init(&sys);
    storage_load_all(&sys);
    if (question_count(&sys) < QUESTION_COUNT) {
        seed_builtin_questions(&sys);
    }
    account_ensure_admin(&sys);
    app_run(&sys);
    storage_save_all(&sys);
    model_free(&sys);
    printf("Data saved. Bye.\n");
    return 0;
}
