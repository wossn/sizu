/* Module M9: program entry and main loop. */

#include <stdio.h>
#include "common.h"
#include "main.h"
#include "model.h"
#include "account.h"
#include "question.h"
#include "quiz.h"
#include "competition.h"
#include "score.h"
#include "detail.h"
#include "storage.h"
#include "ui.h"

/* Show the main menu. */
void app_show_menu(void)
{
    ui_show_main_menu();
}

/* Dispatch one menu choice to the matching module. */
void app_dispatch(int choice, QuizSystem *sys)
{
    int sub;

    switch (choice) {
    case 1:
        question_management_ui(sys);
        break;
    case 2:
        quiz_start_practice_ui(sys);
        break;
    case 3:
        account_register_ui(sys);
        break;
    case 4:
        ui_print_header("账户登录 / 退出登录");
        printf("  1. 登录\n");
        printf("  2. 退出登录\n");
        printf("  0. 返回主菜单\n");
        sub = ui_read_int("请选择: ");
        if (sub == 1) {
            account_login_ui(sys);
        } else if (sub == 2) {
            account_logout_ui(sys);
        } else if (sub != 0) {
            printf("输入有误，请重试。\n");
        }
        break;
    case 5:
        account_change_password_ui(sys);
        break;
    case 6:
        competition_start_ui(sys);
        break;
    case 7:
        score_query_ui(sys);
        break;
    case 8:
        score_rank_ui(sys);
        break;
    case 9:
        detail_query_ui(sys);
        break;
    case 10:
        break;                 /* handled in app_run */
    default:
        printf("输入有误，请重试。\n");
        break;
    }
}

/* Main loop: show menu -> read choice -> dispatch until quit. */
void app_run(QuizSystem *sys)
{
    int choice;
    for (;;) {
        app_show_menu();
        choice = ui_read_int("Select: ");
        if (choice == 10) {
            break;
        }
        app_dispatch(choice, sys);
    }
}

int main(void)
{
    int ret = 0;
    QuizSystem sys;

    model_init(&sys);
    storage_load_all(&sys);
    account_ensure_admin(&sys);
    app_run(&sys);
    storage_save_all(&sys);
    model_free(&sys);

    printf("Data saved. Bye.\n");
    return ret;
}
