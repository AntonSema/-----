// Lab1.cpp : Точка входу для класичного застосунку Windows (ЛР №1, варіант Ж = 24).
#include "framework.h"
#include "Lab1.h"
#include "module1.h"
#include "module2.h"

#define MAX_LOADSTRING 100
#define MAX_OUTPUT_LEN 256

// Глобальні змінні:
HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];
static WCHAR g_szOutputText[MAX_OUTPUT_LEN] = L""; // Буфер результату для виводу в головному вікні

// Попередні оголошення функцій модуля:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

static LRESULT      OnCommand(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
static void         OnPaint(HWND hWnd);
static void         OnWork1(HWND hWnd);
static void         OnWork2(HWND hWnd);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                      _In_opt_ HINSTANCE hPrevInstance,
                      _In_ LPWSTR lpCmdLine,
                      _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_LAB1, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    if (!InitInstance(hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAcceleratorsW(hInstance, MAKEINTRESOURCEW(IDC_LAB1));
    MSG msg;

    // Головний цикл обробки повідомлень:
    while (GetMessageW(&msg, nullptr, 0, 0))
    {
        if (!TranslateAcceleratorW(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    return (int)msg.wParam;
}

// Реєстрація класу головного вікна
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;
    wcex.cbSize = sizeof(WNDCLASSEXW);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_LAB1));
    wcex.hCursor        = LoadCursorW(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_LAB1);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIconW(wcex.hInstance, MAKEINTRESOURCEW(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

// Створення та відображення головного вікна
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance;

    HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, 640, 420, nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        return FALSE;
    }

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

// Callback-функція головного вікна (структурована версія)
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        return OnCommand(hWnd, message, wParam, lParam);

    case WM_PAINT:
        OnPaint(hWnd);
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Обробник повідомлення WM_COMMAND
static LRESULT OnCommand(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    int wmId = LOWORD(wParam);
    switch (wmId)
    {
    case ID_ACTIONS_WORK1:
        OnWork1(hWnd);
        break;
    case ID_ACTIONS_WORK2:
        OnWork2(hWnd);
        break;
    case IDM_ABOUT:
        DialogBoxW(hInst, MAKEINTRESOURCEW(IDD_ABOUTBOX), hWnd, About);
        break;
    case IDM_EXIT:
        DestroyWindow(hWnd);
        break;
    default:
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Обробник пункту меню "Робота1" (виклик модуля 1)
static void OnWork1(HWND hWnd)
{
    WCHAR textBuf[200] = L"";
    if (Func_MOD1(hWnd, textBuf, 200) != 0)
    {
        swprintf_s(g_szOutputText, MAX_OUTPUT_LEN, L"Введений текст: %s", textBuf);
        InvalidateRect(hWnd, nullptr, TRUE);
    }
}

// Обробник пункту меню "Робота2" (виклик модуля 2)
static void OnWork2(HWND hWnd)
{
    int number = 0;
    if (Func_MOD2(hWnd, &number) != 0)
    {
        swprintf_s(g_szOutputText, MAX_OUTPUT_LEN, L"Вибране число: %d", number);
        InvalidateRect(hWnd, nullptr, TRUE);
    }
}

// Обробник повідомлення WM_PAINT
static void OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    if (g_szOutputText[0] != L'\0')
    {
        TextOutW(hdc, 24, 24, g_szOutputText, (int)wcslen(g_szOutputText));
    }

    EndPaint(hWnd, &ps);
}

// Обробник вікна діалогу "Про програму"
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
