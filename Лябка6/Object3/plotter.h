#pragma once
#include <windows.h>
#include <vector>
#include <utility>
#include "../Common/ipc_protocol.h"

class GraphPlotter
{
public:
    GraphPlotter();

    void SetCallerWindow(HWND hWndCaller);
    void OnCreate(HWND hWnd);
    void OnCopyData(HWND hWnd, WPARAM wParam, LPARAM lParam);
    void OnPaint(HWND hWnd);

private:
    HWND m_hWndCaller;
    Lab6Params m_params;
    std::vector<std::pair<int, int>> m_points;
    bool m_hasData;

    void LoadFromClipboardAndSort(HWND hWnd);
};
