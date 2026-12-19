#include "framework.h"
#include "Lab4.h"
#include "my_editor.h"
#include "toolbar.h"
#include "point_shape.h"
#include "line_shape.h"
#include "rect_shape.h"
#include "ellipse_shape.h"
#include "lineoo_shape.h"
#include "cube_shape.h"

#pragma comment(lib, "comctl32.lib")

#define MAX_LOADSTRING 100

// Глобальні змінні
HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

// Варіант Ж = 24 (парний): динамічний об'єкт класу MyEditor
MyEditor* ped = nullptr;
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

    INITCOMMONCONTROLSEX icex = {};
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_BAR_CLASSES;
    InitCommonControlsEx(&icex);
    InitCommonControls();

    if (LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING) == 0)
    {
        lstrcpyW(szTitle, L"Lab4");
    }
    if (LoadStringW(hInstance, IDC_LAB4, szWindowClass, MAX_LOADSTRING) == 0)
    {
        lstrcpyW(szWindowClass, L"LAB4CLASS");
    }

    if (!MyRegisterClass(hInstance))
    {
        MessageBoxW(nullptr, L"Помилка реєстрації класу вікна (RegisterClassExW).", L"Lab4 — Помилка", MB_ICONERROR | MB_OK);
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
    wcex.hIcon          = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_LAB4));
    if (!wcex.hIcon) wcex.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wcex.hCursor        = LoadCursorW(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName   = FindResourceW(hInstance, MAKEINTRESOURCEW(IDC_LAB4), RT_MENU)
                            ? MAKEINTRESOURCEW(IDC_LAB4)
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
        CW_USEDEFAULT, 0, 960, 650,
        nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        WCHAR buf[128];
        wsprintfW(buf, L"Не вдалося створити головне вікно (GetLastError = %lu).", GetLastError());
        MessageBoxW(nullptr, buf, L"Lab4 — Помилка", MB_ICONERROR | MB_OK);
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
        ped = new MyEditor();
        toolbar.OnCreate(hWnd, hInst);
        ped->Start(new PointShape(), hWnd);
        toolbar.PressButton(ID_TOOL_POINT);
        break;

    case WM_SIZE:
        toolbar.OnSize(hWnd);
        break;

    case WM_NOTIFY:
        toolbar.OnNotify(hWnd, wParam, lParam);
        break;

    case WM_LBUTTONDOWN:
        if (ped) ped->OnLBdown(hWnd);
        break;

    case WM_LBUTTONUP:
        if (ped) ped->OnLBup(hWnd);
        break;

    case WM_MOUSEMOVE:
        if (ped) ped->OnMouseMove(hWnd);
        break;

    case WM_PAINT:
    {
        // BeginPaint / EndPaint викликаються завжди, незалежно від стану ped
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        if (ped) ped->OnPaint(hWnd, hdc);
        EndPaint(hWnd, &ps);
        break;
    }

    case WM_COMMAND:
    {
        int wmId = LOWORD(wParam);
        switch (wmId)
        {
        case IDM_POINT:
        case ID_TOOL_POINT:
            if (ped) ped->Start(new PointShape(), hWnd);
            toolbar.PressButton(ID_TOOL_POINT);
            break;

        case IDM_LINE:
        case ID_TOOL_LINE:
            if (ped) ped->Start(new LineShape(), hWnd);
            toolbar.PressButton(ID_TOOL_LINE);
            break;

        case IDM_RECT:
        case ID_TOOL_RECT:
            if (ped) ped->Start(new RectShape(), hWnd);
            toolbar.PressButton(ID_TOOL_RECT);
            break;

        case IDM_ELLIPSE:
        case ID_TOOL_ELLIPSE:
            if (ped) ped->Start(new EllipseShape(), hWnd);
            toolbar.PressButton(ID_TOOL_ELLIPSE);
            break;

        case IDM_LINEOO:
        case ID_TOOL_LINEOO:
            if (ped) ped->Start(new LineOOShape(), hWnd);
            toolbar.PressButton(ID_TOOL_LINEOO);
            break;

        case IDM_CUBE:
        case ID_TOOL_CUBE:
            if (ped) ped->Start(new CubeShape(), hWnd);
            toolbar.PressButton(ID_TOOL_CUBE);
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
        delete ped;
        ped = nullptr;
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
