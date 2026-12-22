#!/usr/bin/env bash
# Build script for the Environmental Quiz (pure C, gcc).
set -e
gcc -std=c11 -Wall -Wextra -o quiz \
    main.c model.c account.c question.c quiz.c competition.c \
    score.c detail.c storage.c ui.c common.c
echo "[OK] ./quiz generated. Run: ./quiz"
