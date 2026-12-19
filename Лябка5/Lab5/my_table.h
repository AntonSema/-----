#pragma once

#include "framework.h"
#include <string>
#include <vector>

// Власні ідентифікатори ресурсів незалежного модуля my_table
#define IDD_MY_TABLE            500
#define IDC_TABLE_LIST          501
#define IDC_BTN_DELETE          502

// Тип Callback-функції для зворотного зв'язку з клієнтом без створення залежностей
typedef void (*TableRowCallback)(int index);

struct TableRow
{
    std::wstring name;
    long x1, y1, x2, y2;
};

// Повністю незалежний клас немодального вікна таблиці об'єктів
class MyTable
{
private:
    HWND hWndDlg;
    std::vector<TableRow> rows;
    TableRowCallback onSelectCb;
    TableRowCallback onDeleteCb;

    static MyTable* s_activeTable;
    static INT_PTR CALLBACK DlgProc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

    void InitColumns(HWND hList);
    void PopulateList(HWND hList);
    void AppendRowToList(HWND hList, int idx, const TableRow& r);

public:
    MyTable();
    ~MyTable();

    void Toggle(HWND hParent, HINSTANCE hInst);
    void Close();
    bool IsOpen() const;
    bool HandleDialogMessage(MSG* pMsg) const;

    void Add(const wchar_t* name, long x1, long y1, long x2, long y2);
    void RemoveRow(int index);
    void Clear();

    void SetOnSelectCallback(TableRowCallback cb);
    void SetOnDeleteCallback(TableRowCallback cb);
};
