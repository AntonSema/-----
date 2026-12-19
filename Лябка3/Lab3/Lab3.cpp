#include "framework.h"
#include "Lab3.h"
#include "shape_editor.h"
#include "toolbar.h"

#pragma comment(lib, "comctl32.lib")

#define MAX_LOADSTRING 100

// Глобальні змінні
HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

// Об'єкти графічного редактора та панелі інструментів
ShapeObjectsEditor editor;
MyToolBar toolbar;

// Прототипи функцій модуля
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                      _In_opt_ HINSTANCE hPrevInstance,
                      _In_ LPWSTR lpCmdLine,
                      _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // Ініціалізація бібліотеки Common Controls (для Toolbar)
    INITCOMMONCONTROLSEX icex = {};
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_BAR_CLASSES;
    InitCommonControlsEx(&icex);
    InitCommonControls();

    if (LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING) == 0)
    {
        lstrcpyW(szTitle, L"Lab3");
    }
    if (LoadStringW(hInstance, IDC_LAB3, szWindowClass, MAX_LOADSTRING) == 0)
    {
        lstrcpyW(szWindowClass, L"LAB3CLASS");
    }

    if (!MyRegisterClass(hInstance))
    {
        MessageBoxW(nullptr, L"Помилка реєстрації класу вікна (RegisterClassExW).", L"Lab3 — Помилка", MB_ICONERROR | MB_OK);
        return FALSE;
    }

    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}

ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex = {};
    wcex.cbSize         = sizeof(WNDCLASSEXW);
    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_LAB3));
    if (!wcex.hIcon) wcex.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wcex.hCursor        = LoadCursorW(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName   = FindResourceW(hInstance, MAKEINTRESOURCEW(IDC_LAB3), RT_MENU)
                            ? MAKEINTRESOURCEW(IDC_LAB3)
                            : nullptr;
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIconW(wcex.hInstance, MAKEINTRESOURCEW(IDI_SMALL));
    if (!wcex.hIconSm) wcex.hIconSm = wcex.hIcon;

    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance;

    HWND hWnd = CreateWindowW(
        szWindowClass,
        szTitle,
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, 0, 900, 620,
        nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        WCHAR buf[128];
        wsprintfW(buf, L"Не вдалося створити головне вікно (GetLastError = %lu).", GetLastError());
        MessageBoxW(nullptr, buf, L"Lab3 — Помилка", MB_ICONERROR | MB_OK);
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        toolbar.OnCreate(hWnd, hInst);
        editor.StartPointEditor(hWnd);
        toolbar.PressButton(ID_TOOL_POINT);
        break;

    case WM_SIZE:
        toolbar.OnSize(hWnd);
        break;

    case WM_NOTIFY:
        toolbar.OnNotify(hWnd, wParam, lParam);
        break;

    case WM_LBUTTONDOWN:
        editor.OnLBdown(hWnd);
        break;

    case WM_LBUTTONUP:
        editor.OnLBup(hWnd);
        break;

    case WM_MOUSEMOVE:
        editor.OnMouseMove(hWnd);
        break;

    case WM_PAINT:
        editor.OnPaint(hWnd);
        break;

    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        switch (wmId)
        {
        case IDM_POINT:
        case ID_TOOL_POINT:
            editor.StartPointEditor(hWnd);
            toolbar.PressButton(ID_TOOL_POINT);
            break;

        case IDM_LINE:
        case ID_TOOL_LINE:
            editor.StartLineEditor(hWnd);
            toolbar.PressButton(ID_TOOL_LINE);
            break;

        case IDM_RECT:
        case ID_TOOL_RECT:
            editor.StartRectEditor(hWnd);
            toolbar.PressButton(ID_TOOL_RECT);
            break;

        case IDM_ELLIPSE:
        case ID_TOOL_ELLIPSE:
            editor.StartEllipseEditor(hWnd);
            toolbar.PressButton(ID_TOOL_ELLIPSE);
            break;

        case IDM_ABOUT:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            break;

        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;

        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
