#include "framework.h"
#include "manager.h"
#include "params_dlg.h"
#include <cstdio>

SystemManager::SystemManager()
    : m_hWndMain(nullptr)
    , m_hWndObj2(nullptr)
    , m_hWndObj3(nullptr)
    , m_state(ManagerState::Idle)
    , m_params{ 15, -10, 50, -20, 40 }
    , m_sessionCount(0)
{
}

void SystemManager::AddLog(const std::wstring& line)
{
    SYSTEMTIME st;
    GetLocalTime(&st);
    wchar_t prefix[32];
    swprintf(prefix, 32, L"[%02d:%02d:%02d] ", st.wHour, st.wMinute, st.wSecond);
    m_log.push_back(std::wstring(prefix) + line);
    if (m_log.size() > 80)
        m_log.erase(m_log.begin());
    if (m_hWndMain)
        InvalidateRect(m_hWndMain, nullptr, TRUE);
}

std::wstring SystemManager::GetStateText() const
{
    switch (m_state)
    {
    case ManagerState::Idle:          return L"Стан 0: Очікування команди (готовий до роботи)";
    case ManagerState::ParamsEntered: return L"Стан 1: Параметри введені";
    case ManagerState::WaitObj2Ready: return L"Стан 2: Запуск Object2.exe, очікування HWND...";
    case ManagerState::Obj2Known:     return L"Стан 3: HWND Object2 отримано";
    case ManagerState::WaitObj2Done:  return L"Стан 4: Очікування генерації даних від Object2...";
    case ManagerState::Obj2Completed: return L"Стан 5: Object2 записав дані в Clipboard";
    case ManagerState::WaitObj3Ready: return L"Стан 6: Запуск Object3.exe, очікування HWND...";
    case ManagerState::Obj3Known:     return L"Стан 7: HWND Object3 отримано";
    case ManagerState::WaitObj3Done:  return L"Стан 8: Очікування побудови графіка від Object3...";
    case ManagerState::Completed:     return L"Стан 9: Роботу завершено";
    default:                          return L"Невідомий стан";
    }
}

void SystemManager::OnCreate(HWND hWnd)
{
    m_hWndMain = hWnd;
    AddLog(L"Менеджер Lab6 запущено. Оберіть «Робота -> Задати параметри і виконати...» (або F5).");
}

bool SystemManager::LaunchChildProgram(HWND hWnd, const wchar_t* exeName)
{
    // Визначаємо каталог, у якому розташований Lab6.exe
    wchar_t modulePath[MAX_PATH] = { 0 };
    GetModuleFileNameW(nullptr, modulePath, MAX_PATH);
    wchar_t* lastSlash = wcsrchr(modulePath, L'\\');
    std::wstring dir = lastSlash ? std::wstring(modulePath, lastSlash - modulePath + 1) : L"";
    std::wstring fullExe = dir + exeName;

    // Перевіряємо наявність виконуваного файлу
    if (GetFileAttributesW(fullExe.c_str()) == INVALID_FILE_ATTRIBUTES)
    {
        std::wstring err = L"Не знайдено програму-компонент:\n" + fullExe +
            L"\n\nПереконайтеся, що Lab6.exe, Object2.exe та Object3.exe зібрані в одну папку.";
        MessageBoxW(hWnd, err.c_str(), L"Помилка запуску компонента", MB_OK | MB_ICONERROR);
        return false;
    }

    // Формуємо командний рядок: "<шлях>\ObjectX.exe" <HWND Lab6 як ціле число>
    unsigned long long hwndVal = static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(hWnd));
    wchar_t cmdW[MAX_PATH + 64] = { 0 };
    swprintf(cmdW, MAX_PATH + 64, L"\"%s\" %llu", fullExe.c_str(), hwndVal);

    // Спершу пробуємо WinExec (згідно з методичним посібником, с. 93)
    char cmdA[MAX_PATH * 2 + 64] = { 0 };
    BOOL usedDefault = FALSE;
    int converted = WideCharToMultiByte(CP_ACP, 0, cmdW, -1, cmdA, sizeof(cmdA), nullptr, &usedDefault);
    if (converted > 0 && !usedDefault)
    {
        UINT res = WinExec(cmdA, SW_SHOW);
        if (res > 31)
            return true;
    }

    // Надійний резервний варіант для шляхів із кирилицею/Unicode — CreateProcessW
    STARTUPINFOW si = { 0 };
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi = { 0 };
    if (CreateProcessW(fullExe.c_str(), cmdW, nullptr, nullptr, FALSE, 0, nullptr, dir.c_str(), &si, &pi))
    {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        return true;
    }
    return false;
}

void SystemManager::OnStartSession(HINSTANCE hInst, HWND hWnd)
{
    if (!Func_ParamsDlg(hInst, hWnd, m_params))
        return;

    m_sessionCount++;
    m_state = ManagerState::ParamsEntered;

    wchar_t msg[256];
    swprintf(msg, 256, L"--- Сеанс #%d: nPoint=%ld, X=[%ld..%ld], Y=[%ld..%ld] ---",
        m_sessionCount, m_params.nPoint, m_params.xMin, m_params.xMax, m_params.yMin, m_params.yMax);
    AddLog(msg);

    // Перевіряємо через FindWindowW, чи вже працює Object2 (метод. посібник, с. 92, 100)
    m_hWndObj2 = FindWindowW(OBJ2_CLASS_NAME, nullptr);
    if (m_hWndObj2 && IsWindow(m_hWndObj2))
    {
        AddLog(L"[Стан 1->3] Object2 вже запущено (FindWindowW успішний).");
        SendParamsToObj2(hWnd);
    }
    else
    {
        m_state = ManagerState::WaitObj2Ready;
        AddLog(L"[Стан 1->2] Object2 не знайдено — запускаємо Object2.exe...");
        if (!LaunchChildProgram(hWnd, L"Object2.exe"))
        {
            m_state = ManagerState::Idle;
            AddLog(L"Помилка запуску Object2.exe. Повернення у Стан 0.");
        }
    }
}

void SystemManager::OnObj2Ready(HWND hWnd, HWND hWndObj2)
{
    m_hWndObj2 = hWndObj2;
    AddLog(L"[Стан 2->3] Отримано HWND від Object2 (WM_COMMAND / MSG_OBJ2_READY).");
    if (m_state == ManagerState::WaitObj2Ready)
    {
        SendParamsToObj2(hWnd);
    }
}

void SystemManager::SendParamsToObj2(HWND hWnd)
{
    m_state = ManagerState::Obj2Known;
    if (!m_hWndObj2 || !IsWindow(m_hWndObj2))
    {
        m_state = ManagerState::Idle;
        AddLog(L"Помилка: вікно Object2 недоступне.");
        return;
    }

    long paramsArr[5] = { m_params.nPoint, m_params.xMin, m_params.xMax, m_params.yMin, m_params.yMax };
    m_state = ManagerState::WaitObj2Done;
    AddLog(L"[Стан 3->4] Надіслано 5 параметрів у Object2 через WM_COPYDATA.");
    SendCopyData(m_hWndObj2, hWnd, paramsArr, sizeof(paramsArr), COPYDATA_PARAMS);
}

void SystemManager::OnObj2Done(HWND hWnd, HWND hWndObj2)
{
    m_hWndObj2 = hWndObj2;
    m_state = ManagerState::Obj2Completed;
    AddLog(L"[Стан 4->5] Object2 згенерував пари (x, y) та записав у Clipboard Windows.");
    ProceedToObj3(hWnd);
}

void SystemManager::ProceedToObj3(HWND hWnd)
{
    // Перевіряємо через FindWindowW, чи вже працює Object3 (метод. посібник, с. 101)
    m_hWndObj3 = FindWindowW(OBJ3_CLASS_NAME, nullptr);
    if (m_hWndObj3 && IsWindow(m_hWndObj3))
    {
        AddLog(L"[Стан 5->7] Object3 вже запущено (FindWindowW успішний).");
        SendParamsToObj3(hWnd);
    }
    else
    {
        m_state = ManagerState::WaitObj3Ready;
        AddLog(L"[Стан 5->6] Object3 не знайдено — запускаємо Object3.exe...");
        if (!LaunchChildProgram(hWnd, L"Object3.exe"))
        {
            m_state = ManagerState::Idle;
            AddLog(L"Помилка запуску Object3.exe. Повернення у Стан 0.");
        }
    }
}

void SystemManager::OnObj3Ready(HWND hWnd, HWND hWndObj3)
{
    m_hWndObj3 = hWndObj3;
    AddLog(L"[Стан 6->7] Отримано HWND від Object3 (WM_COMMAND / MSG_OBJ3_READY).");
    if (m_state == ManagerState::WaitObj3Ready)
    {
        SendParamsToObj3(hWnd);
    }
}

void SystemManager::SendParamsToObj3(HWND hWnd)
{
    m_state = ManagerState::Obj3Known;
    if (!m_hWndObj3 || !IsWindow(m_hWndObj3))
    {
        m_state = ManagerState::Idle;
        AddLog(L"Помилка: вікно Object3 недоступне.");
        return;
    }

    long paramsArr[5] = { m_params.nPoint, m_params.xMin, m_params.xMax, m_params.yMin, m_params.yMax };
    m_state = ManagerState::WaitObj3Done;
    AddLog(L"[Стан 7->8] Надіслано команду та діапазони у Object3 через WM_COPYDATA.");
    SendCopyData(m_hWndObj3, hWnd, paramsArr, sizeof(paramsArr), COPYDATA_PLOT);
}

void SystemManager::OnObj3Done(HWND hWnd, HWND hWndObj3)
{
    m_hWndObj3 = hWndObj3;
    m_state = ManagerState::Completed;
    AddLog(L"[Стан 8->9] Object3 зчитав Clipboard та побудував графік y = f(x).");

    OnArrangeWindows(hWnd);

    m_state = ManagerState::Idle;
    AddLog(L"[Стан 9->0] Сеанс завершено. Lab6 активний і готовий до нового запуску.");
}

void SystemManager::OnArrangeWindows(HWND hWnd)
{
    RECT rcWork = { 0, 0, 1280, 720 };
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &rcWork, 0);

    int workW = rcWork.right - rcWork.left;
    int workH = rcWork.bottom - rcWork.top;
    int topH = static_cast<int>(workH * 0.28);
    if (topH < 185) topH = 185;
    int botH = workH - topH;
    int obj2W = static_cast<int>(workW * 0.34);
    int obj3W = workW - obj2W;

    // Зверху — Lab6 (Менеджер)
    MoveWindow(hWnd, rcWork.left, rcWork.top, workW, topH, TRUE);

    // Знизу зліва — Object2 (Таблиця числових значень)
    HWND hObj2 = FindWindowW(OBJ2_CLASS_NAME, nullptr);
    if (hObj2 && IsWindow(hObj2))
    {
        ShowWindow(hObj2, SW_RESTORE);
        MoveWindow(hObj2, rcWork.left, rcWork.top + topH, obj2W, botH, TRUE);
    }

    // Знизу справа — Object3 (Графік y = f(x))
    HWND hObj3 = FindWindowW(OBJ3_CLASS_NAME, nullptr);
    if (hObj3 && IsWindow(hObj3))
    {
        ShowWindow(hObj3, SW_RESTORE);
        MoveWindow(hObj3, rcWork.left + obj2W, rcWork.top + topH, obj3W, botH, TRUE);
    }

    // Залишаємо Lab6 активним (вимога №3 методички, с. 102)
    SetForegroundWindow(hWnd);
}

void SystemManager::OnClearLog(HWND hWnd)
{
    m_log.clear();
    AddLog(L"Журнал очищено.");
    InvalidateRect(hWnd, nullptr, TRUE);
}

void SystemManager::OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    RECT rc;
    GetClientRect(hWnd, &rc);

    // Подвійна буферизація
    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
    HBITMAP oldBmp = static_cast<HBITMAP>(SelectObject(memDC, memBmp));

    HBRUSH bgBrush = CreateSolidBrush(RGB(246, 248, 252));
    FillRect(memDC, &rc, bgBrush);
    DeleteObject(bgBrush);

    // Верхня панель статусу
    RECT headerRc = { 0, 0, rc.right, 44 };
    HBRUSH hdrBrush = CreateSolidBrush(RGB(27, 79, 138));
    FillRect(memDC, &headerRc, hdrBrush);
    DeleteObject(hdrBrush);

    HFONT hFontTitle = CreateFontW(18, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HFONT hFontLog = CreateFontW(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        FIXED_PITCH | FF_MODERN, L"Consolas");

    SetBkMode(memDC, TRANSPARENT);
    HFONT oldFont = static_cast<HFONT>(SelectObject(memDC, hFontTitle));
    SetTextColor(memDC, RGB(255, 255, 255));

    wchar_t headerText[256];
    swprintf(headerText, 256, L"Lab6 (Менеджер, Варіант 0)  |  %s  |  Параметри: n=%ld, X=[%ld..%ld], Y=[%ld..%ld]",
        GetStateText().c_str(), m_params.nPoint, m_params.xMin, m_params.xMax, m_params.yMin, m_params.yMax);
    RECT txtRc = { 12, 10, rc.right - 12, 38 };
    DrawTextW(memDC, headerText, -1, &txtRc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    // Журнал подій (останні рядки, що поміщаються у вікні)
    SelectObject(memDC, hFontLog);
    SetTextColor(memDC, RGB(30, 41, 59));
    int lineH = 19;
    int topY = 52;
    int maxLines = (rc.bottom - topY - 8) / lineH;
    if (maxLines < 1) maxLines = 1;

    int startIdx = static_cast<int>(m_log.size()) - maxLines;
    if (startIdx < 0) startIdx = 0;

    int y = topY;
    for (size_t i = static_cast<size_t>(startIdx); i < m_log.size(); ++i)
    {
        TextOutW(memDC, 14, y, m_log[i].c_str(), static_cast<int>(m_log[i].size()));
        y += lineH;
    }

    SelectObject(memDC, oldFont);
    DeleteObject(hFontTitle);
    DeleteObject(hFontLog);

    BitBlt(hdc, 0, 0, rc.right, rc.bottom, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);

    EndPaint(hWnd, &ps);
}

void SystemManager::OnDestroy()
{
    // Автоматично завершуємо Object2 та Object3 при закритті Lab6 (вимога №5, с. 102)
    HWND hObj2 = FindWindowW(OBJ2_CLASS_NAME, nullptr);
    if (hObj2 && IsWindow(hObj2))
        PostMessageW(hObj2, WM_CLOSE, 0, 0);
    else if (m_hWndObj2 && IsWindow(m_hWndObj2))
        PostMessageW(m_hWndObj2, WM_CLOSE, 0, 0);

    HWND hObj3 = FindWindowW(OBJ3_CLASS_NAME, nullptr);
    if (hObj3 && IsWindow(hObj3))
        PostMessageW(hObj3, WM_CLOSE, 0, 0);
    else if (m_hWndObj3 && IsWindow(m_hWndObj3))
        PostMessageW(m_hWndObj3, WM_CLOSE, 0, 0);
}
