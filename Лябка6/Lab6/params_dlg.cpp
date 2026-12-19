#include "framework.h"
#include "Resource.h"
#include "params_dlg.h"
#include <cwchar>

// Вказівник на структуру параметрів для поточного модального діалогу
static Lab6Params* g_pParams = nullptr;

static bool ParseLongField(HWND hDlg, int ctrlId, long& outVal)
{
    wchar_t buf[64] = { 0 };
    GetDlgItemTextW(hDlg, ctrlId, buf, 64);
    wchar_t* endPtr = nullptr;
    long val = std::wcstol(buf, &endPtr, 10);
    if (endPtr == buf || (*endPtr != L'\0' && *endPtr != L' '))
        return false;
    outVal = val;
    return true;
}

static void OnParamsInit(HWND hDlg)
{
    if (!g_pParams) return;
    SetDlgItemInt(hDlg, IDC_EDIT_NPOINT, static_cast<UINT>(g_pParams->nPoint), TRUE);
    SetDlgItemInt(hDlg, IDC_EDIT_XMIN,   static_cast<UINT>(g_pParams->xMin),   TRUE);
    SetDlgItemInt(hDlg, IDC_EDIT_XMAX,   static_cast<UINT>(g_pParams->xMax),   TRUE);
    SetDlgItemInt(hDlg, IDC_EDIT_YMIN,   static_cast<UINT>(g_pParams->yMin),   TRUE);
    SetDlgItemInt(hDlg, IDC_EDIT_YMAX,   static_cast<UINT>(g_pParams->yMax),   TRUE);
}

static bool OnParamsOk(HWND hDlg)
{
    Lab6Params tmp = { 0, 0, 0, 0, 0 };
    if (!ParseLongField(hDlg, IDC_EDIT_NPOINT, tmp.nPoint) ||
        !ParseLongField(hDlg, IDC_EDIT_XMIN,   tmp.xMin)   ||
        !ParseLongField(hDlg, IDC_EDIT_XMAX,   tmp.xMax)   ||
        !ParseLongField(hDlg, IDC_EDIT_YMIN,   tmp.yMin)   ||
        !ParseLongField(hDlg, IDC_EDIT_YMAX,   tmp.yMax))
    {
        MessageBoxW(hDlg, L"Усі поля повинні містити коректні цілі числа.", L"Помилка введення", MB_OK | MB_ICONWARNING);
        return false;
    }
    if (tmp.nPoint < 2 || tmp.nPoint > 500)
    {
        MessageBoxW(hDlg, L"Кількість точок nPoint має бути в межах від 2 до 500.", L"Помилка введення", MB_OK | MB_ICONWARNING);
        return false;
    }
    if (tmp.xMin >= tmp.xMax)
    {
        MessageBoxW(hDlg, L"Значення xMin повинно бути строго меншим за xMax.", L"Помилка введення", MB_OK | MB_ICONWARNING);
        return false;
    }
    if (tmp.yMin >= tmp.yMax)
    {
        MessageBoxW(hDlg, L"Значення yMin повинно бути строго меншим за yMax.", L"Помилка введення", MB_OK | MB_ICONWARNING);
        return false;
    }
    if (g_pParams) *g_pParams = tmp;
    return true;
}

static INT_PTR CALLBACK ParamsDlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        OnParamsInit(hDlg);
        return TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK)
        {
            if (OnParamsOk(hDlg))
                EndDialog(hDlg, IDOK);
            return TRUE;
        }
        if (LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

int Func_ParamsDlg(HINSTANCE hInst, HWND hWndParent, Lab6Params& params)
{
    g_pParams = &params;
    INT_PTR res = DialogBoxW(hInst, MAKEINTRESOURCEW(IDD_PARAMS), hWndParent, ParamsDlgProc);
    g_pParams = nullptr;
    return (res == IDOK) ? 1 : 0;
}
