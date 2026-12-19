#include "framework.h"
#include "module2.h"
#include "module2.rh"

// Внутрішні змінні модуля
static int s_pos = 1;
static int* s_pOutValue = nullptr;

// Оголошення внутрішніх функцій модуля
static INT_PTR CALLBACK DlgProc_MOD2(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
static INT_PTR OnInit_MOD2(HWND hDlg);
static void OnHScroll_MOD2(HWND hDlg, WPARAM wParam);
static void OnOk_MOD2(HWND hDlg);

// Інтерфейсна функція-оболонка виклику вікна діалогу
int Func_MOD2(HWND hWnd, int* outValue)
{
    s_pOutValue = outValue;

    HINSTANCE hInst = (HINSTANCE)GetWindowLongPtr(hWnd, GWLP_HINSTANCE);
    return (int)DialogBox(hInst, MAKEINTRESOURCE(IDD_DIALOG_MOD2), hWnd, DlgProc_MOD2);
}

// Callback-функція вікна діалогу (структурована версія)
static INT_PTR CALLBACK DlgProc_MOD2(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);

    switch (message)
    {
    case WM_INITDIALOG:
        return OnInit_MOD2(hDlg);

    case WM_HSCROLL:
        OnHScroll_MOD2(hDlg, wParam);
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK)
        {
            OnOk_MOD2(hDlg);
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

// Обробник ініціалізації вікна діалогу
static INT_PTR OnInit_MOD2(HWND hDlg)
{
    HWND hScroll = GetDlgItem(hDlg, IDC_SCROLLBAR_MOD2);
    s_pos = 1;

    SetScrollRange(hScroll, SB_CTL, 1, 100, FALSE);
    SetScrollPos(hScroll, SB_CTL, s_pos, TRUE);
    SetDlgItemInt(hDlg, IDC_STATIC_VAL_MOD2, s_pos, FALSE);

    return (INT_PTR)TRUE;
}

// Обробник руху повзуна горизонтального скролінгу (WM_HSCROLL)
static void OnHScroll_MOD2(HWND hDlg, WPARAM wParam)
{
    HWND hScroll = GetDlgItem(hDlg, IDC_SCROLLBAR_MOD2);
    int pos = GetScrollPos(hScroll, SB_CTL);

    switch (LOWORD(wParam))
    {
    case SB_LINELEFT:
        pos--;
        break;
    case SB_LINERIGHT:
        pos++;
        break;
    case SB_PAGELEFT:
        pos -= 10;
        break;
    case SB_PAGERIGHT:
        pos += 10;
        break;
    case SB_LEFT:
        pos = 1;
        break;
    case SB_RIGHT:
        pos = 100;
        break;
    case SB_THUMBPOSITION:
    case SB_THUMBTRACK:
        pos = HIWORD(wParam);
        break;
    default:
        return;
    }

    if (pos < 1) pos = 1;
    if (pos > 100) pos = 100;

    s_pos = pos;
    SetScrollPos(hScroll, SB_CTL, s_pos, TRUE);
    SetDlgItemInt(hDlg, IDC_STATIC_VAL_MOD2, s_pos, FALSE);
}

// Обробник натискання кнопки "Так"
static void OnOk_MOD2(HWND hDlg)
{
    if (s_pOutValue != nullptr)
    {
        *s_pOutValue = s_pos;
    }
    EndDialog(hDlg, 1);
}
