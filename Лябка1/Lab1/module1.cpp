#include "framework.h"
#include "module1.h"
#include "module1.rh"

// Внутрішні змінні модуля (невидимі для інших модулів)
static WCHAR* s_pOutBuf = nullptr;
static int s_maxLen = 0;

// Оголошення внутрішніх функцій модуля
static INT_PTR CALLBACK DlgProc_MOD1(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
static INT_PTR OnInit_MOD1(HWND hDlg);
static void OnOk_MOD1(HWND hDlg);

// Інтерфейсна функція-оболонка виклику вікна діалогу
int Func_MOD1(HWND hWnd, WCHAR* outBuf, int maxLen)
{
    s_pOutBuf = outBuf;
    s_maxLen = maxLen;

    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE);
    return (int)DialogBox(hInst, MAKEINTRESOURCE(IDD_DIALOG_MOD1), hWnd, DlgProc_MOD1);
}

// Callback-функція вікна діалогу (структурована версія)
static INT_PTR CALLBACK DlgProc_MOD1(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);

    switch (message)
    {
    case WM_INITDIALOG:
        return OnInit_MOD1(hDlg);

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK)
        {
            OnOk_MOD1(hDlg);
            return (INT_PTR)TRUE;
        }
        if (LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, 0);
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

// Обробник повідомлення WM_INITDIALOG
static INT_PTR OnInit_MOD1(HWND hDlg)
{
    SetFocus(GetDlgItem(hDlg, IDC_EDIT_MOD1));
    return (INT_PTR)FALSE; // FALSE, оскільки фокус встановлено явно
}

// Обробник натискання кнопки "Так"
static void OnOk_MOD1(HWND hDlg)
{
    if (s_pOutBuf != nullptr && s_maxLen > 0)
    {
        GetDlgItemTextW(hDlg, IDC_EDIT_MOD1, s_pOutBuf, s_maxLen);
    }
    EndDialog(hDlg, 1);
}
