#include "framework.h"
#include "Lab6.h"
#include "manager.h"

#define MAX_LOADSTRING 100

static HINSTANCE hInst = nullptr;
static WCHAR szTitle[MAX_LOADSTRING];
static WCHAR szWindowClass[MAX_LOADSTRING];
static SystemManager g_manager;

static ATOM MyRegisterClass(HINSTANCE hInstance);
static BOOL InitInstance(HINSTANCE hInstance, int nCmdShow);
static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
static INT_PTR CALLBACK AboutDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

int APIENTRY wWinMain(HINSTANCE hInstance,
                      HINSTANCE hPrevInstance,
                      LPWSTR lpCmdLine,
                      int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    INITCOMMONCONTROLSEX icex = { sizeof(INITCOMMONCONTROLSEX), ICC_WIN95_CLASSES };
    InitCommonControlsEx(&icex);

    if (!LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING))
        swprintf(szTitle, MAX_LOADSTRING, L"%s", L"Lab6 — Менеджер системи об'єктів");
    if (!LoadStringW(hInstance, IDC_LAB6, szWindowClass, MAX_LOADSTRING))
        swprintf(szWindowClass, MAX_LOADSTRING, L"%s", LAB6_CLASS_NAME);

    MyRegisterClass(hInstance);

    if (!InitInstance(hInstance, nCmdShow))
        return FALSE;

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return static_cast<int>(msg.wParam);
}

static ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex = { 0 };
    wcex.cbSize = sizeof(WNDCLASSEXW);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = WndProc;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_LAB6));
    if (!wcex.hIcon) wcex.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wcex.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcex.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_LAB6);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_SMALL));
    if (!wcex.hIconSm) wcex.hIconSm = wcex.hIcon;
    return RegisterClassExW(&wcex);
}

static BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance;

    RECT rcWork = { 0, 0, 1280, 720 };
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &rcWork, 0);
    int w = rcWork.right - rcWork.left;
    int h = static_cast<int>((rcWork.bottom - rcWork.top) * 0.28);
    if (h < 220) h = 220;

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        rcWork.left, rcWork.top, w, h, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        wchar_t err[128];
        swprintf(err, 128, L"Не вдалося створити вікно Lab6 (код %lu).", GetLastError());
        MessageBoxW(nullptr, err, L"Помилка", MB_OK | MB_ICONERROR);
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);
    return TRUE;
}

static void OnCommand(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    // Обробка службових повідомлень від Object2 та Object3 (wParam >= 10000)
    if (wParam == MSG_OBJ2_READY)
    {
        g_manager.OnObj2Ready(hWnd, reinterpret_cast<HWND>(lParam));
        return;
    }
    if (wParam == MSG_OBJ2_DONE)
    {
        g_manager.OnObj2Done(hWnd, reinterpret_cast<HWND>(lParam));
        return;
    }
    if (wParam == MSG_OBJ3_READY)
    {
        g_manager.OnObj3Ready(hWnd, reinterpret_cast<HWND>(lParam));
        return;
    }
    if (wParam == MSG_OBJ3_DONE)
    {
        g_manager.OnObj3Done(hWnd, reinterpret_cast<HWND>(lParam));
        return;
    }

    switch (LOWORD(wParam))
    {
    case IDM_START_WORK:
        g_manager.OnStartSession(hInst, hWnd);
        break;
    case IDM_ARRANGE:
        g_manager.OnArrangeWindows(hWnd);
        break;
    case IDM_CLEAR_LOG:
        g_manager.OnClearLog(hWnd);
        break;
    case IDM_ABOUT:
        DialogBoxW(hInst, MAKEINTRESOURCEW(IDD_ABOUTBOX), hWnd, AboutDlgProc);
        break;
    case IDM_EXIT:
        DestroyWindow(hWnd);
        break;
    default:
        break;
    }
}

static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        g_manager.OnCreate(hWnd);
        return 0;

    case WM_KEYDOWN:
        if (wParam == VK_F5)
            g_manager.OnStartSession(hInst, hWnd);
        return 0;

    case WM_COMMAND:
        OnCommand(hWnd, wParam, lParam);
        return 0;

    case WM_PAINT:
        g_manager.OnPaint(hWnd);
        return 0;

    case WM_DESTROY:
        g_manager.OnDestroy();
        PostQuitMessage(0);
        return 0;

    default:
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }
}

static INT_PTR CALLBACK AboutDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return TRUE;
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return TRUE;
        }
        break;
    }
    return FALSE;
}
