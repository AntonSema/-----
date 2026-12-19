#include "framework.h"
#include "my_table.h"

MyTable* MyTable::s_activeTable = nullptr;

MyTable::MyTable()
    : hWndDlg(NULL), onSelectCb(nullptr), onDeleteCb(nullptr) {}

MyTable::~MyTable()
{
    Close();
}

void MyTable::InitColumns(HWND hList)
{
    SendMessageW(hList, LVM_SETEXTENDEDLISTVIEWSTYLE, 0,
        LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    const wchar_t* headers[5] = { L"Назва", L"x1", L"y1", L"x2", L"y2" };
    const int widths[5] = { 165, 60, 60, 60, 60 };

    for (int i = 0; i < 5; ++i)
    {
        LVCOLUMNW lvc = {};
        lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_FMT;
        lvc.fmt = (i == 0) ? LVCFMT_LEFT : LVCFMT_RIGHT;
        lvc.cx = widths[i];
        lvc.pszText = const_cast<LPWSTR>(headers[i]);
        SendMessageW(hList, LVM_INSERTCOLUMNW, i, (LPARAM)&lvc);
    }
}

void MyTable::AppendRowToList(HWND hList, int idx, const TableRow& r)
{
    LVITEMW lvi = {};
    lvi.mask = LVIF_TEXT;
    lvi.iItem = idx;
    lvi.iSubItem = 0;
    lvi.pszText = const_cast<LPWSTR>(r.name.c_str());
    SendMessageW(hList, LVM_INSERTITEMW, 0, (LPARAM)&lvi);

    long coords[4] = { r.x1, r.y1, r.x2, r.y2 };
    WCHAR buf[32];
    for (int c = 0; c < 4; ++c)
    {
        wsprintfW(buf, L"%ld", coords[c]);
        LVITEMW sub = {};
        sub.iSubItem = c + 1;
        sub.pszText = buf;
        SendMessageW(hList, LVM_SETITEMTEXTW, idx, (LPARAM)&sub);
    }
}

void MyTable::PopulateList(HWND hList)
{
    SendMessageW(hList, LVM_DELETEALLITEMS, 0, 0);
    for (int i = 0; i < (int)rows.size(); ++i)
    {
        AppendRowToList(hList, i, rows[i]);
    }
}

void MyTable::Toggle(HWND hParent, HINSTANCE hInst)
{
    if (hWndDlg != NULL)
    {
        PostMessageW(hWndDlg, WM_SYSCOMMAND, SC_CLOSE, 0);
        return;
    }

    s_activeTable = this;
    hWndDlg = CreateDialogW(hInst, MAKEINTRESOURCEW(IDD_MY_TABLE), hParent, DlgProc);
    if (hWndDlg != NULL)
    {
        ShowWindow(hWndDlg, SW_SHOW);
        UpdateWindow(hWndDlg);
    }
}

void MyTable::Close()
{
    if (hWndDlg != NULL)
    {
        DestroyWindow(hWndDlg);
        hWndDlg = NULL;
    }
}

bool MyTable::IsOpen() const
{
    return hWndDlg != NULL;
}

bool MyTable::HandleDialogMessage(MSG* pMsg) const
{
    return (hWndDlg != NULL) && (IsDialogMessageW(hWndDlg, pMsg) != 0);
}

void MyTable::Add(const wchar_t* name, long x1, long y1, long x2, long y2)
{
    TableRow r = { name ? name : L"", x1, y1, x2, y2 };
    int idx = (int)rows.size();
    rows.push_back(r);

    if (hWndDlg != NULL)
    {
        HWND hList = GetDlgItem(hWndDlg, IDC_TABLE_LIST);
        if (hList)
        {
            AppendRowToList(hList, idx, r);
            SendMessageW(hList, LVM_ENSUREVISIBLE, idx, FALSE);
        }
    }
}

void MyTable::RemoveRow(int index)
{
    if (index < 0 || index >= (int)rows.size()) return;
    rows.erase(rows.begin() + index);

    if (hWndDlg != NULL)
    {
        HWND hList = GetDlgItem(hWndDlg, IDC_TABLE_LIST);
        if (hList)
        {
            SendMessageW(hList, LVM_DELETEITEM, index, 0);
        }
    }
}

void MyTable::Clear()
{
    rows.clear();
    if (hWndDlg != NULL)
    {
        HWND hList = GetDlgItem(hWndDlg, IDC_TABLE_LIST);
        if (hList)
        {
            SendMessageW(hList, LVM_DELETEALLITEMS, 0, 0);
        }
    }
}

void MyTable::SetOnSelectCallback(TableRowCallback cb) { onSelectCb = cb; }
void MyTable::SetOnDeleteCallback(TableRowCallback cb) { onDeleteCb = cb; }

INT_PTR CALLBACK MyTable::DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    MyTable* self = s_activeTable;

    switch (message)
    {
    case WM_INITDIALOG:
    {
        HWND hList = GetDlgItem(hDlg, IDC_TABLE_LIST);
        if (self && hList)
        {
            self->InitColumns(hList);
            self->PopulateList(hList);
        }
        return (INT_PTR)TRUE;
    }

    case WM_NOTIFY:
    {
        LPNMHDR pnmh = (LPNMHDR)lParam;
        if (self && pnmh && pnmh->idFrom == IDC_TABLE_LIST && pnmh->code == LVN_ITEMCHANGED)
        {
            LPNMLISTVIEW pnmv = (LPNMLISTVIEW)lParam;
            if ((pnmv->uChanged & LVIF_STATE) && (pnmv->uNewState & LVIS_SELECTED))
            {
                if (self->onSelectCb) self->onSelectCb(pnmv->iItem);
            }
            else if ((pnmv->uChanged & LVIF_STATE) && (pnmv->uOldState & LVIS_SELECTED) && !(pnmv->uNewState & LVIS_SELECTED))
            {
                // Перевірка, чи залишився виділений інший рядок
                HWND hList = GetDlgItem(hDlg, IDC_TABLE_LIST);
                int sel = (int)SendMessageW(hList, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
                if (sel == -1 && self->onSelectCb) self->onSelectCb(-1);
            }
        }
        break;
    }

    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
        {
            DestroyWindow(hDlg);
            return (INT_PTR)TRUE;
        }
        break;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDC_BTN_DELETE && self)
        {
            HWND hList = GetDlgItem(hDlg, IDC_TABLE_LIST);
            int sel = (int)SendMessageW(hList, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
            if (sel >= 0 && self->onDeleteCb)
            {
                self->onDeleteCb(sel);
            }
            return (INT_PTR)TRUE;
        }
        if (LOWORD(wParam) == IDCANCEL)
        {
            DestroyWindow(hDlg);
            return (INT_PTR)TRUE;
        }
        break;

    case WM_DESTROY:
        if (self)
        {
            self->hWndDlg = NULL;
            if (self->onSelectCb) self->onSelectCb(-1);
        }
        break;
    }
    return (INT_PTR)FALSE;
}
