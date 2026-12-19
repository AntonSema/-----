#pragma once

#include "framework.h"

class MyToolBar
{
private:
    HWND hwndToolBar;
    UINT currentToolId;

public:
    MyToolBar();
    ~MyToolBar() = default;

    void OnCreate(HWND hWnd, HINSTANCE hInst);
    void OnSize(HWND hWnd);
    void OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam);
    void PressButton(UINT toolId);
};
