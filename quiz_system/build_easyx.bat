@echo off
chcp 65001 >nul
cd /d "%~dp0"
title 环保知识问答竞赛 - UI 版编译

echo.
echo   ============================================
echo      环保知识问答竞赛  UI 版（easyX）编译
echo   ============================================
echo.

where g++ >nul 2>nul
if errorlevel 1 (
    echo   [错误] 未找到 g++，请确认 MinGW-w64 已加入 PATH。
    goto :fail
)

g++ -std=c++11 -Wall -Wextra -O2 -o quiz_ui.exe quiz_ui.cpp ui_easyx.cpp -leasyxw -lgdi32 -lole32 -loleaut32 -luuid -limm32 -lmsimg32
if errorlevel 1 (
    echo.
    echo   [编译失败] 常见原因：
    echo     1. 未安装 EasyX for MinGW，或装的是 MBCS 版却链接了 -leasyxw
    echo     2. 缺 graphics.h / easyx.h：把 include 里的两个头文件拷到编译器 include 目录
    echo     3. 缺 libeasyxw.a：把 lib_mingw_msvcrt/x64/ 或 lib64/ 下的库拷到 lib 目录
    echo     4. 若你的编译器是 UCRT 版，请改用 lib_mingw_ucrt/x64/ 下的库
    echo   安装指引见 README.md 第 9 节或 https://go.easyx.cn/easyx4mingw
    goto :fail
)

echo   [编译成功] 已生成 quiz_ui.exe
echo   运行：双击 启动UI答题系统.bat 或执行 quiz_ui.exe
echo.
goto :end

:fail
echo.
pause
exit /b 1

:end
pause
