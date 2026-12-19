@echo off
chcp 65001 >nul
echo === Збірка проєкту Lab4 (MinGW-w64) ===
if not exist build mkdir build

echo [1/2] Компіляція ресурсів Lab4.rc...
windres -c 65001 Lab4.rc -O coff -o build\Lab4.res
if errorlevel 1 (
    echo ПОМИЛКА компіляції ресурсів! Перевірте наявність MinGW-w64 у PATH.
    pause
    exit /b 1
)

echo [2/2] Компіляція C++ та статичне лінкування Lab4.exe...
g++ -std=c++17 -Wall -Wextra -g -DUNICODE -D_UNICODE ^
    Lab4.cpp shape.cpp point_shape.cpp line_shape.cpp rect_shape.cpp ellipse_shape.cpp lineoo_shape.cpp cube_shape.cpp my_editor.cpp toolbar.cpp build\Lab4.res ^
    -o build\Lab4.exe -mwindows -municode -static -static-libgcc -static-libstdc++ ^
    -lgdi32 -luser32 -lcomctl32
if errorlevel 1 (
    echo ПОМИЛКА компіляції C++!
    pause
    exit /b 1
)

echo === Готово! Запуск build\Lab4.exe ===
"build\Lab4.exe"
if errorlevel 1 (
    echo Програма завершилася з кодом помилки %ERRORLEVEL%.
    pause
)
