#include "framework.h"
#include "resource.h"
#include "toolbar.h"

MyToolBar::MyToolBar() : hwndToolBar(NULL), currentToolId(0) {}

void MyToolBar::OnCreate(HWND hWnd, HINSTANCE hInst)
{
    TBBUTTON tbb[6];
    ZeroMemory(tbb, sizeof(tbb));

    const UINT ids[6] = {
        ID_TOOL_POINT,
        ID_TOOL_LINE,
        ID_TOOL_RECT,
        ID_TOOL_ELLIPSE,
        ID_TOOL_LINEOO,
        ID_TOOL_CUBE
    };

    for (int i = 0; i < 6; ++i)
    {
        tbb[i].iBitmap = i;
        tbb[i].fsState = TBSTATE_ENABLED;
        tbb[i].fsStyle = TBSTYLE_BUTTON;
        tbb[i].idCommand = ids[i];
    }

    hwndToolBar = CreateToolbarEx(
        hWnd,
        WS_CHILD | WS_VISIBLE | WS_BORDER | WS_CLIPSIBLINGS | CCS_TOP | TBSTYLE_TOOLTIPS,
        IDC_MY_TOOLBAR,
        6,
        hInst,
        IDB_TOOLBAR,
        tbb,
        6,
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
        case ID_TOOL_LINEOO:
            lstrcpy(lpttt->szText, L"Лінія з кружечками");
            break;
        case ID_TOOL_CUBE:
            lstrcpy(lpttt->szText, L"Каркас куба");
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
