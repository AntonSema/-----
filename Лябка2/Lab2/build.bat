@echo off
chcp 65001 >nul
setlocal

where g++ >nul 2>nul
if errorlevel 1 (
    echo [ERROR] g++ ne naiden v PATH. Ustanovite MinGW-w64 ^(WinLibs^) i dobavte papku bin v PATH.
    exit /b 1
)
where windres >nul 2>nul
if errorlevel 1 (
    echo [ERROR] windres ne naiden v PATH. Proverte ustanovku MinGW-w64.
    exit /b 1
)

if not exist build mkdir build

echo [1/5] Kompilatsiia resursiv ^(Lab2.rc^)...
windres --codepage=65001 Lab2.rc -O coff -o build\Lab2.res
if errorlevel 1 exit /b 1

echo [2/5] Rozdilna kompilatsiia shape.cpp...
g++ -std=c++17 -g -Wall -Wextra -DUNICODE -D_UNICODE -c shape.cpp -o build\shape.o
if errorlevel 1 exit /b 1

echo [3/5] Rozdilna kompilatsiia shape_editor.cpp...
g++ -std=c++17 -g -Wall -Wextra -DUNICODE -D_UNICODE -c shape_editor.cpp -o build\shape_editor.o
if errorlevel 1 exit /b 1

echo [4/5] Rozdilna kompilatsiia Lab2.cpp...
g++ -std=c++17 -g -Wall -Wextra -DUNICODE -D_UNICODE -c Lab2.cpp -o build\Lab2.o
if errorlevel 1 exit /b 1

echo [5/5] Linkuvannia build\Lab2.exe...
g++ build\Lab2.o build\shape.o build\shape_editor.o build\Lab2.res -o build\Lab2.exe -mwindows -municode -lgdi32 -luser32
if errorlevel 1 exit /b 1

echo.
echo [OK] Zbirka zavershena uspishno: build\Lab2.exe
