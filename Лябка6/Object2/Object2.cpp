#include "framework.h"
#include "Object2.h"
#include "generator.h"
#include <cwchar>

#define MAX_LOADSTRING 100

static WCHAR szTitle[MAX_LOADSTRING];
static WCHAR szWindowClass[MAX_LOADSTRING];
static DataGenerator g_generator;

static ATOM MyRegisterClass(HINSTANCE hInstance);
static BOOL InitInstance(HINSTANCE hInstance, int nCmdShow);
static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

static HWND ParseCallerHwnd(LPWSTR lpCmdLine)
{
    if (!lpCmdLine || lpCmdLine[0] == L'\0')
        return nullptr;
    wchar_t* endPtr = nullptr;
    unsigned long long val = std::wcstoull(lpCmdLine, &endPtr, 10);
    if (endPtr == lpCmdLine || val == 0)
        return nullptr;
    return reinterpret_cast<HWND>(static_cast<uintptr_t>(val));
}

int APIENTRY wWinMain(HINSTANCE hInstance,
                      HINSTANCE hPrevInstance,
                      LPWSTR lpCmdLine,
                      int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);

    INITCOMMONCONTROLSEX icex = { sizeof(INITCOMMONCONTROLSEX), ICC_WIN95_CLASSES };
    InitCommonControlsEx(&icex);

    // Розбір командного рядка для отримання HWND програми Lab6 (метод. посібник, с. 94)
    g_generator.SetCallerWindow(ParseCallerHwnd(lpCmdLine));

    if (!LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING))
        swprintf(szTitle, MAX_LOADSTRING, L"%s", L"Object2 — Генератор пар точок (x, y)");
    if (!LoadStringW(hInstance, IDC_OBJECT2, szWindowClass, MAX_LOADSTRING))
        swprintf(szWindowClass, MAX_LOADSTRING, L"%s", OBJ2_CLASS_NAME);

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
    wcex.hIcon = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_OBJECT2));
    if (!wcex.hIcon) wcex.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wcex.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcex.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wcex.lpszClassName = szWindowClass;
    wcex.hIconSm = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_SMALL));
    if (!wcex.hIconSm) wcex.hIconSm = wcex.hIcon;
    return RegisterClassExW(&wcex);
}

static BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    HWND hWnd = CreateWindowW(szWindowClass, szTitle,
        WS_OVERLAPPEDWINDOW | WS_VSCROLL,
        CW_USEDEFAULT, CW_USEDEFAULT, 420, 520,
        nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
        return FALSE;

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);
    return TRUE;
}

static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        g_generator.OnCreate(hWnd);
        return 0;

    case WM_COPYDATA:
        g_generator.OnCopyData(hWnd, wParam, lParam);
        return TRUE;

    case WM_SIZE:
        g_generator.OnSize(hWnd);
        return 0;

    case WM_VSCROLL:
        g_generator.OnVScroll(hWnd, wParam);
        return 0;

    case WM_MOUSEWHEEL:
        g_generator.OnMouseWheel(hWnd, wParam);
        return 0;

    case WM_PAINT:
        g_generator.OnPaint(hWnd);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    default:
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }
}
