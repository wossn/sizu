@echo off
chcp 65001 >nul
cd /d "%~dp0"
title 环保知识问答竞赛 · UI 版

if not exist quiz_ui.exe (
    echo   尚未编译，正在调用 build_easyx.bat ...
    call build_easyx.bat
    if not exist quiz_ui.exe goto :end
)

echo.
echo   ========================================
echo      环保知识问答竞赛  UI 版正在启动...
echo      鼠标点击按钮操作
echo   ========================================
echo.
quiz_ui.exe
echo.
echo   程序已退出。按任意键关闭窗口。
pause >nul

:end
