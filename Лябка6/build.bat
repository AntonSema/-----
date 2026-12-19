@echo off
chcp 65001 >nul
setlocal

echo ========================================================
echo   Збірка ЛР №6: Lab6 + Object2 + Object3 (MinGW-w64)
echo ========================================================

where g++ >nul 2>&1
if errorlevel 1 (
    echo [ПОМИЛКА] g++ не знайдено в PATH! Встановіть MSYS2 / MinGW-w64 та додайте bin у PATH.
    pause
    exit /b 1
)

if not exist build mkdir build

echo [1/6] Компіляція ресурсів Lab6...
windres -c 65001 -I Lab6 Lab6\Lab6.rc -O coff -o build\Lab6.res
if errorlevel 1 goto :err

echo [2/6] Компіляція Lab6.exe...
g++ -std=c++17 -O2 -Wall -DUNICODE -D_UNICODE -municode -mwindows ^
    -static -static-libgcc -static-libstdc++ ^
    -I Lab6 -I Common ^
    Lab6\Lab6.cpp Lab6\manager.cpp Lab6\params_dlg.cpp build\Lab6.res ^
    -lcomctl32 -lgdi32 -luser32 -o build\Lab6.exe
if errorlevel 1 goto :err

echo [3/6] Компіляція ресурсів Object2...
windres -c 65001 -I Object2 Object2\Object2.rc -O coff -o build\Object2.res
if errorlevel 1 goto :err

echo [4/6] Компіляція Object2.exe...
g++ -std=c++17 -O2 -Wall -DUNICODE -D_UNICODE -municode -mwindows ^
    -static -static-libgcc -static-libstdc++ ^
    -I Object2 -I Common ^
    Object2\Object2.cpp Object2\generator.cpp build\Object2.res ^
    -lcomctl32 -lgdi32 -luser32 -o build\Object2.exe
if errorlevel 1 goto :err

echo [5/6] Компіляція ресурсів Object3...
windres -c 65001 -I Object3 Object3\Object3.rc -O coff -o build\Object3.res
if errorlevel 1 goto :err

echo [6/6] Компіляція Object3.exe...
g++ -std=c++17 -O2 -Wall -DUNICODE -D_UNICODE -municode -mwindows ^
    -static -static-libgcc -static-libstdc++ ^
    -I Object3 -I Common ^
    Object3\Object3.cpp Object3\plotter.cpp build\Object3.res ^
    -lcomctl32 -lgdi32 -luser32 -o build\Object3.exe
if errorlevel 1 goto :err

echo.
echo [OK] Усі три програми успішно зібрано у папку build\:
echo      - build\Lab6.exe
echo      - build\Object2.exe
echo      - build\Object3.exe
echo.
echo Запуск build\Lab6.exe...
"build\Lab6.exe"
if errorlevel 1 (
    echo [УВАГА] Lab6.exe завершився з кодом %ERRORLEVEL%.
    pause
)
exit /b 0

:err
echo.
echo [ПОМИЛКА] Збірка завершилася невдало!
pause
exit /b 1
