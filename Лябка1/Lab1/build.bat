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

echo [1/5] Kompilatsiia resursiv ^(Lab1.rc + module1.rc + module2.rc^)...
windres --codepage=65001 Lab1.rc -O coff -o build\Lab1.res
if errorlevel 1 exit /b 1

echo [2/5] Rozdilna kompilatsiia module1.cpp...
g++ -std=c++17 -g -Wall -Wextra -DUNICODE -D_UNICODE -c module1.cpp -o build\module1.o
if errorlevel 1 exit /b 1

echo [3/5] Rozdilna kompilatsiia module2.cpp...
g++ -std=c++17 -g -Wall -Wextra -DUNICODE -D_UNICODE -c module2.cpp -o build\module2.o
if errorlevel 1 exit /b 1

echo [4/5] Rozdilna kompilatsiia Lab1.cpp...
g++ -std=c++17 -g -Wall -Wextra -DUNICODE -D_UNICODE -c Lab1.cpp -o build\Lab1.o
if errorlevel 1 exit /b 1

echo [5/5] Linkuvannia build\Lab1.exe...
g++ build\Lab1.o build\module1.o build\module2.o build\Lab1.res -o build\Lab1.exe -mwindows -municode -lgdi32 -luser32
if errorlevel 1 exit /b 1

echo.
echo [OK] Zbirka zavershena uspishno: build\Lab1.exe
