@echo off
chcp 65001 >nul
echo === Збірка проєкту Lab5 (MinGW-w64) ===
if not exist build mkdir build

echo [1/2] Компіляція ресурсів Lab5.rc (разом із my_table.rc)...
windres -c 65001 Lab5.rc -O coff -o build\Lab5.res
if errorlevel 1 (
    echo ПОМИЛКА компіляції ресурсів!
    pause
    exit /b 1
)

echo [2/2] Компіляція C++ та статичне лінкування Lab5.exe...
g++ -std=c++17 -Wall -Wextra -g -DUNICODE -D_UNICODE ^
    Lab5.cpp shape.cpp point_shape.cpp line_shape.cpp rect_shape.cpp ellipse_shape.cpp lineoo_shape.cpp cube_shape.cpp my_editor.cpp my_table.cpp toolbar.cpp build\Lab5.res ^
    -o build\Lab5.exe -mwindows -municode -static -static-libgcc -static-libstdc++ ^
    -lgdi32 -luser32 -lcomctl32
if errorlevel 1 (
    echo ПОМИЛКА компіляції C++!
    pause
    exit /b 1
)

echo === Готово! Запуск build\Lab5.exe ===
"build\Lab5.exe"
if errorlevel 1 (
    echo Програма завершилася з кодом помилки %ERRORLEVEL%.
    pause
)
