@echo off
chcp 65001 >nul
cd /d "%~dp0"
title 环保知识问答竞赛
echo.
echo   ========================================
echo      环保知识问答竞赛  正在启动...
echo   ========================================
echo.
quiz_single.exe
echo.
echo   程序已退出。按任意键关闭窗口。
pause >nul
