#ifndef ACCOUNT_H
#define ACCOUNT_H

/* Module M3: account - register, login, logout, password and permission. */

#include "common.h"

/* Account list operations */
Account *account_find_by_username(QuizSystem *sys, const char *username);
int      account_username_exists(QuizSystem *sys, const char *username);
Account *account_create(const char *username, const char *password,
                        const char *name, const char *className,
                        const char *studentId, char role);
int      account_add_tail(QuizSystem *sys, Account *a);
void     account_ensure_admin(QuizSystem *sys);

/* Login and permission */
int      account_verify(QuizSystem *sys, const char *username, const char *password);
int      account_login(QuizSystem *sys, const char *username, const char *password);
void     account_logout(QuizSystem *sys);
int      account_is_logged_in(QuizSystem *sys);
int      account_is_admin(QuizSystem *sys);
int      admin_require_admin(QuizSystem *sys);

/* Password */
int      account_password_confirm(const char *first, const char *second);
int      account_change_password(QuizSystem *sys, const char *oldPwd, const char *newPwd);
void     account_read_password(char *buf, int maxLen);

/* Release and UI */
void     account_free_all(QuizSystem *sys);
void     account_register_ui(QuizSystem *sys);
void     account_login_ui(QuizSystem *sys);
void     account_logout_ui(QuizSystem *sys);
void     account_change_password_ui(QuizSystem *sys);

#endif /* ACCOUNT_H */
