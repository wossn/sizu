/* Module M3: account - register, login, logout, password and permission. TODO: impl... */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "account.h"
#include "ui.h"

/* Find an account by username. Return NULL if not found. */
Account *account_find_by_username(QuizSystem *sys, const char *username)
{
    (void)sys; (void)username;
    /* TODO: traverse sys->accountHead; strcmp(node->username, username) == 0 */
    return NULL;
}

/* Return 1 if the username already exists, else 0. */
int account_username_exists(QuizSystem *sys, const char *username)
{
    (void)sys; (void)username;
    /* TODO: return account_find_by_username(sys, username) != NULL; */
    return 0;
}

/* Create a new account node (with class, student id and role). */
Account *account_create(const char *username, const char *password,
                        const char *name, const char *className,
                        const char *studentId, char role)
{
    (void)username; (void)password; (void)name;
    (void)className; (void)studentId; (void)role;
    /* TODO: malloc an Account; copy fields with common_str_copy; role = role; next = NULL */
    return NULL;
}

/* Append an account node to the tail. Return 0 on success. */
int account_add_tail(QuizSystem *sys, Account *a)
{
    (void)sys; (void)a;
    /* TODO: if head is NULL set head; else walk to tail and link; sys->accountCount++ */
    return 0;
}

/* Ensure the built-in administrator admin/admin123 exists at startup. */
void account_ensure_admin(QuizSystem *sys)
{
    (void)sys;
    /* TODO: if (!account_username_exists(sys, ADMIN_USERNAME))
     *       account_add_tail(sys, account_create(ADMIN_USERNAME, ADMIN_PASSWORD,
     *                       ADMIN_NAME, "", "", ROLE_ADMIN)); */
}

/* Verify username + password. Return 1 if correct. */
int account_verify(QuizSystem *sys, const char *username, const char *password)
{
    (void)sys; (void)username; (void)password;
    /* TODO: find account, compare password, return 1 on match else 0 */
    return 0;
}

/* Login: on success set isLoggedIn / loggedInName / loggedInRole. */
int account_login(QuizSystem *sys, const char *username, const char *password)
{
    (void)sys; (void)username; (void)password;
    /* TODO: if account_verify(...) then fill sys login fields and return 1 */
    return 0;
}

/* Logout: clear all login fields. */
void account_logout(QuizSystem *sys)
{
    (void)sys;
    /* TODO: sys->isLoggedIn = 0; sys->loggedInName[0] = '\0'; sys->loggedInRole = ROLE_USER; */
}

/* Return 1 if currently logged in. */
int account_is_logged_in(QuizSystem *sys)
{
    (void)sys;
    /* TODO: return sys->isLoggedIn; */
    return 0;
}

/* Return 1 if the current user is an administrator. */
int account_is_admin(QuizSystem *sys)
{
    (void)sys;
    /* TODO: return sys->isLoggedIn && sys->loggedInRole == ROLE_ADMIN; */
    return 0;
}

/* Admin guard for question management. Return 1 if allowed, else print hint and return 0. */
int admin_require_admin(QuizSystem *sys)
{
    (void)sys;
    /* TODO: if not logged in print "Please login as admin first";
     *       if logged in but not admin print "Admin only";
     *       otherwise return 1. */
    return 0;
}

/* Return 1 if the two passwords are identical. */
int account_password_confirm(const char *first, const char *second)
{
    (void)first; (void)second;
    /* TODO: return strcmp(first, second) == 0; */
    return 0;
}

/* Change the current user's password. Return 0 on success, -1 on failure. */
int account_change_password(QuizSystem *sys, const char *oldPwd, const char *newPwd)
{
    (void)sys; (void)oldPwd; (void)newPwd;
    /* TODO: find current account by loggedInName; verify oldPwd; overwrite password */
    return -1;
}

/* Read a password char by char, echo '*'. Enter ends input. */
void account_read_password(char *buf, int maxLen)
{
    (void)buf; (void)maxLen;
    /* TODO: Windows conio.h getch loop, echo '*', handle backspace, stop on Enter;
     *       fallback to util_read_string if getch unavailable. */
}

/* Free the account list. */
void account_free_all(QuizSystem *sys)
{
    (void)sys;
    /* TODO: traverse sys->accountHead, free each node, set head = NULL, count = 0 */
}

/* UI: register (username / password twice / name / class / student id). */
void account_register_ui(QuizSystem *sys)
{
    (void)sys;
    /* TODO: read fields; confirm two passwords; create as ROLE_USER and append */
}

/* UI: login. */
void account_login_ui(QuizSystem *sys)
{
    (void)sys;
    /* TODO: read username + password, call account_login */
}

/* UI: logout. */
void account_logout_ui(QuizSystem *sys)
{
    (void)sys;
    /* TODO: call account_logout and print a hint */
}

/* UI: change password (verify old, enter new twice). */
void account_change_password_ui(QuizSystem *sys)
{
    (void)sys;
    /* TODO: require login; read old password and new password twice; call account_change_password */
}
