#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include "../Common/ipc_protocol.h"

// Стани скінченного автомата обміну повідомленнями (метод. посібник, рис. 6.3 - 6.4)
enum class ManagerState
{
    Idle = 0,          // Стан 0: початковий стан (очікування команди користувача)
    ParamsEntered = 1, // Стан 1: параметри введені
    WaitObj2Ready = 2, // Стан 2: запущено Object2, очікуємо його HWND
    Obj2Known = 3,     // Стан 3: HWND Object2 відомий
    WaitObj2Done = 4,  // Стан 4: параметри надіслано Object2, очікуємо завершення
    Obj2Completed = 5, // Стан 5: Object2 записав дані в Clipboard
    WaitObj3Ready = 6, // Стан 6: запущено Object3, очікуємо його HWND
    Obj3Known = 7,     // Стан 7: HWND Object3 відомий
    WaitObj3Done = 8,  // Стан 8: команду надіслано Object3, очікуємо побудову графіка
    Completed = 9      // Стан 9: сеанс завершено, повернення у стан 0
};

class SystemManager
{
public:
    SystemManager();

    void OnCreate(HWND hWnd);
    void OnStartSession(HINSTANCE hInst, HWND hWnd);
    void OnObj2Ready(HWND hWnd, HWND hWndObj2);
    void OnObj2Done(HWND hWnd, HWND hWndObj2);
    void OnObj3Ready(HWND hWnd, HWND hWndObj3);
    void OnObj3Done(HWND hWnd, HWND hWndObj3);
    void OnArrangeWindows(HWND hWnd);
    void OnClearLog(HWND hWnd);
    void OnPaint(HWND hWnd);
    void OnDestroy();

private:
    HWND m_hWndMain;
    HWND m_hWndObj2;
    HWND m_hWndObj3;
    ManagerState m_state;
    Lab6Params m_params;
    int m_sessionCount;
    std::vector<std::wstring> m_log;

    void SendParamsToObj2(HWND hWnd);
    void ProceedToObj3(HWND hWnd);
    void SendParamsToObj3(HWND hWnd);
    bool LaunchChildProgram(HWND hWnd, const wchar_t* exeName);
    void AddLog(const std::wstring& line);
    std::wstring GetStateText() const;
};
