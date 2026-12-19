#include "framework.h"
#include "resource.h"
#include "toolbar.h"

MyToolBar::MyToolBar() : hwndToolBar(NULL), currentToolId(0) {}

void MyToolBar::OnCreate(HWND hWnd, HINSTANCE hInst)
{
    TBBUTTON tbb[4];
    ZeroMemory(tbb, sizeof(tbb));

    tbb[0].iBitmap = 0;
    tbb[0].fsState = TBSTATE_ENABLED;
    tbb[0].fsStyle = TBSTYLE_BUTTON;
    tbb[0].idCommand = ID_TOOL_POINT;

    tbb[1].iBitmap = 1;
    tbb[1].fsState = TBSTATE_ENABLED;
    tbb[1].fsStyle = TBSTYLE_BUTTON;
    tbb[1].idCommand = ID_TOOL_LINE;

    tbb[2].iBitmap = 2;
    tbb[2].fsState = TBSTATE_ENABLED;
    tbb[2].fsStyle = TBSTYLE_BUTTON;
    tbb[2].idCommand = ID_TOOL_RECT;

    tbb[3].iBitmap = 3;
    tbb[3].fsState = TBSTATE_ENABLED;
    tbb[3].fsStyle = TBSTYLE_BUTTON;
    tbb[3].idCommand = ID_TOOL_ELLIPSE;

    hwndToolBar = CreateToolbarEx(
        hWnd,
        WS_CHILD | WS_VISIBLE | WS_BORDER | WS_CLIPSIBLINGS | CCS_TOP | TBSTYLE_TOOLTIPS,
        IDC_MY_TOOLBAR,
        4,
        hInst,
        IDB_TOOLBAR,
        tbb,
        4,
        24, 24, 24, 24,
        sizeof(TBBUTTON));
}

void MyToolBar::OnSize(HWND hWnd)
{
    if (hwndToolBar)
    {
        RECT rc, rw;
        GetClientRect(hWnd, &rc);
        GetWindowRect(hwndToolBar, &rw);
        MoveWindow(
            hwndToolBar,
            0, 0,
            rc.right - rc.left,
            rw.bottom - rw.top,
            FALSE);
    }
}

void MyToolBar::OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    (void)hWnd;
    (void)wParam;
    LPNMHDR pnmh = (LPNMHDR)lParam;
    if (!pnmh) return;

    if (pnmh->code == TTN_NEEDTEXT)
    {
        LPTOOLTIPTEXT lpttt = (LPTOOLTIPTEXT)lParam;
        switch (lpttt->hdr.idFrom)
        {
        case ID_TOOL_POINT:
            lstrcpy(lpttt->szText, L"Крапка");
            break;
        case ID_TOOL_LINE:
            lstrcpy(lpttt->szText, L"Лінія");
            break;
        case ID_TOOL_RECT:
            lstrcpy(lpttt->szText, L"Прямокутник");
            break;
        case ID_TOOL_ELLIPSE:
            lstrcpy(lpttt->szText, L"Еліпс");
            break;
        default:
            lstrcpy(lpttt->szText, L"Невідома команда");
            break;
        }
    }
}

void MyToolBar::PressButton(UINT toolId)
{
    if (!hwndToolBar) return;

    if (currentToolId != 0)
    {
        SendMessage(hwndToolBar, TB_PRESSBUTTON, currentToolId, FALSE);
    }
    currentToolId = toolId;
    SendMessage(hwndToolBar, TB_PRESSBUTTON, currentToolId, TRUE);
}
