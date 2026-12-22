@echo off
chcp 65001 >nul
cd /d "%~dp0"
title EasyX 环境自检

echo.
echo   ===== EasyX 可用性验证（对应"先完成 easyX 可用性验证"）=====
echo.

echo   [1/4] 编译器 g++
where g++ >nul 2>nul
if errorlevel 1 ( echo   未找到 g++，请把 MinGW-w64 加入 PATH & goto :fail )
for /f "delims=" %%V in ('g++ --version ^| findstr /r "g++"') do echo   %%V
echo.

echo   [2/4] 头文件 graphics.h / easyx.h
echo #include ^<graphics.h^> > _easyx_hdr.cpp
g++ -E _easyx_hdr.cpp -o nul 2> _easyx_check.err
if errorlevel 1 (
    echo   未找到 graphics.h —— 需要安装 EasyX for MinGW
    echo   请把 easyx.h / graphics.h 拷到：
    echo     D:\soft\mingw64\mingw64\x86_64-w64-mingw32\include
    echo   注意不是 D:\soft\mingw64\mingw64\include（该目录不在 g++ 搜索路径里）
    echo   库文件放到 D:\soft\mingw64\mingw64\x86_64-w64-mingw32\lib
    echo   详见 README.md 第 9.3 节
    type _easyx_check.err
    del /q _easyx_hdr.cpp _easyx_check.err >nul 2>nul
    goto :fail
)
echo   graphics.h 可用
del /q _easyx_hdr.cpp _easyx_check.err >nul 2>nul
echo.

echo   [3/4] 库 libeasyxw.a（Unicode 版）链接测试
echo #define UNICODE > _easyx_min.cpp
echo #define _UNICODE >> _easyx_min.cpp
echo #include ^<graphics.h^> >> _easyx_min.cpp
echo int main(void){ initgraph(640,480); circle(320,240,100); _getch(); closegraph(); return 0; } >> _easyx_min.cpp
g++ -std=c++11 -o _easyx_min.exe _easyx_min.cpp -leasyxw -lgdi32 -lole32 -loleaut32 -luuid -limm32 -lmsimg32 2> _easyx_link.err
if errorlevel 1 (
    echo   链接失败：缺 libeasyxw.a，或库与编译器字符集版本不匹配
    type _easyx_link.err
    del /q _easyx_min.cpp _easyx_link.err >nul 2>nul
    goto :fail
)
echo   库链接成功
del /q _easyx_min.cpp _easyx_min.exe _easyx_link.err >nul 2>nul
echo.

echo   [4/4] UI 骨架语法检查
g++ -std=c++11 -Wall -Wextra -fsyntax-only quiz_ui.cpp ui_easyx.cpp 2> _syntax.err
if errorlevel 1 (
    echo   语法检查失败：
    type _syntax.err
    del /q _syntax.err >nul 2>nul
    goto :fail
)
echo   quiz_ui.cpp / ui_easyx.cpp 语法检查通过
del /q _syntax.err >nul 2>nul
echo.
echo   ===== 环境就绪，执行 build_easyx.bat 编译 =====
echo.
pause
exit /b 0

:fail
echo.
echo   ===== 环境未就绪，请按 README.md 第 9 节安装 EasyX for MinGW =====
echo.
pause
exit /b 1
