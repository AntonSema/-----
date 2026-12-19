#pragma once
#include <windows.h>
#include <vector>
#include <utility>
#include "../Common/ipc_protocol.h"

class DataGenerator
{
public:
    DataGenerator();

    void SetCallerWindow(HWND hWndCaller);
    void OnCreate(HWND hWnd);
    void OnCopyData(HWND hWnd, WPARAM wParam, LPARAM lParam);
    void OnPaint(HWND hWnd);
    void OnVScroll(HWND hWnd, WPARAM wParam);
    void OnMouseWheel(HWND hWnd, WPARAM wParam);
    void OnSize(HWND hWnd);

private:
    HWND m_hWndCaller;
    Lab6Params m_params;
    std::vector<std::pair<int, int>> m_points;
    int m_scrollPos;
    bool m_hasData;

    void GenerateAndCopyToClipboard(HWND hWnd);
    void UpdateScrollBar(HWND hWnd);
};
