@echo off
chcp 65001 >nul
echo === Збірка проєкту Lab3 (MinGW-w64) ===
if not exist build mkdir build

echo [1/2] Компіляція ресурсів Lab3.rc...
windres -c 65001 Lab3.rc -O coff -o build\Lab3.res
if errorlevel 1 (
    echo ПОМИЛКА компіляції ресурсів! Перевірте наявність MinGW-w64 у PATH.
    pause
    exit /b 1
)

echo [2/2] Компіляція C++ та лінкування Lab3.exe...
g++ -std=c++17 -Wall -Wextra -g -DUNICODE -D_UNICODE ^
    Lab3.cpp shape.cpp shape_editor.cpp toolbar.cpp build\Lab3.res ^
    -o build\Lab3.exe -mwindows -municode -static -static-libgcc -static-libstdc++ ^
    -lgdi32 -luser32 -lcomctl32
if errorlevel 1 (
    echo ПОМИЛКА компіляції C++!
    pause
    exit /b 1
)

echo === Готово! Запуск build\Lab3.exe ===
"build\Lab3.exe"
if errorlevel 1 (
    echo Програма завершилася з кодом помилки %ERRORLEVEL%.
    pause
)
