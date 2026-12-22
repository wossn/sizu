@echo off
chcp 65001 >nul
echo ========================================
echo   Build: Environmental Quiz (pure C)
echo ========================================
gcc -std=c11 -Wall -Wextra -o quiz.exe main.c model.c account.c question.c quiz.c competition.c score.c detail.c storage.c ui.c common.c
if errorlevel 1 (
    echo.
    echo [FAILED] Fix the errors above and retry.
) else (
    echo.
    echo [OK] quiz.exe generated. Run: quiz.exe
)
pause
