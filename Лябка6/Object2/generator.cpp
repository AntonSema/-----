#include "framework.h"
#include "generator.h"
#include <algorithm>
#include <random>
#include <sstream>
#include <cstdio>

static constexpr int ROW_HEIGHT = 22;
static constexpr int HEADER_HEIGHT = 72;

DataGenerator::DataGenerator()
    : m_hWndCaller(nullptr)
    , m_params{ 0, 0, 0, 0, 0 }
    , m_scrollPos(0)
    , m_hasData(false)
{
}

void DataGenerator::SetCallerWindow(HWND hWndCaller)
{
    m_hWndCaller = hWndCaller;
}

void DataGenerator::OnCreate(HWND hWnd)
{
    // Якщо програму викликав Lab6 і передав свій HWND у командному рядку — повідомляємо свій HWND
    if (m_hWndCaller && IsWindow(m_hWndCaller))
    {
        PostMessageW(m_hWndCaller, WM_COMMAND, MSG_OBJ2_READY, reinterpret_cast<LPARAM>(hWnd));
    }
}

void DataGenerator::OnCopyData(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    const COPYDATASTRUCT* cds = reinterpret_cast<const COPYDATASTRUCT*>(lParam);
    if (!cds || cds->dwData != COPYDATA_PARAMS || cds->cbData < sizeof(long) * 5)
        return;

    m_hWndCaller = reinterpret_cast<HWND>(wParam);
    const long* p = static_cast<const long*>(cds->lpData);
    m_params.nPoint = p[0];
    m_params.xMin   = p[1];
    m_params.xMax   = p[2];
    m_params.yMin   = p[3];
    m_params.yMax   = p[4];

    GenerateAndCopyToClipboard(hWnd);
}

void DataGenerator::GenerateAndCopyToClipboard(HWND hWnd)
{
    m_points.clear();
    m_scrollPos = 0;

    long count = m_params.nPoint;
    if (count < 2) count = 2;
    if (count > 500) count = 500;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> distX(static_cast<int>(m_params.xMin), static_cast<int>(m_params.xMax));
    std::uniform_int_distribution<int> distY(static_cast<int>(m_params.yMin), static_cast<int>(m_params.yMax));

    std::ostringstream oss;
    oss << "x\ty\r\n";

    m_points.reserve(static_cast<size_t>(count));
    for (long i = 0; i < count; ++i)
    {
        int x = distX(gen);
        int y = distY(gen);
        m_points.emplace_back(x, y);
        oss << x << "\t" << y << "\r\n";
    }

    m_hasData = true;
    std::string clipText = oss.str();
    PutTextToClipboard(hWnd, clipText.c_str());

    UpdateScrollBar(hWnd);
    InvalidateRect(hWnd, nullptr, TRUE);

    // Повідомляємо Lab6 про успішне завершення генерації та запису в Clipboard
    if (m_hWndCaller && IsWindow(m_hWndCaller))
    {
        PostMessageW(m_hWndCaller, WM_COMMAND, MSG_OBJ2_DONE, reinterpret_cast<LPARAM>(hWnd));
    }
}

void DataGenerator::UpdateScrollBar(HWND hWnd)
{
    RECT rc;
    GetClientRect(hWnd, &rc);
    int visibleRows = (rc.bottom - HEADER_HEIGHT - 8) / ROW_HEIGHT;
    if (visibleRows < 1) visibleRows = 1;

    int totalRows = static_cast<int>(m_points.size());
    SCROLLINFO si = { 0 };
    si.cbSize = sizeof(SCROLLINFO);
    si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    si.nMin = 0;
    si.nMax = (totalRows > 0) ? (totalRows - 1) : 0;
    si.nPage = static_cast<UINT>(visibleRows);
    if (m_scrollPos > std::max(0, totalRows - visibleRows))
        m_scrollPos = std::max(0, totalRows - visibleRows);
    si.nPos = m_scrollPos;
    SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
}

void DataGenerator::OnSize(HWND hWnd)
{
    UpdateScrollBar(hWnd);
    InvalidateRect(hWnd, nullptr, TRUE);
}

void DataGenerator::OnVScroll(HWND hWnd, WPARAM wParam)
{
    SCROLLINFO si = { sizeof(SCROLLINFO), SIF_ALL };
    GetScrollInfo(hWnd, SB_VERT, &si);

    int pos = si.nPos;
    switch (LOWORD(wParam))
    {
    case SB_LINEUP:        pos -= 1; break;
    case SB_LINEDOWN:      pos += 1; break;
    case SB_PAGEUP:        pos -= static_cast<int>(si.nPage); break;
    case SB_PAGEDOWN:      pos += static_cast<int>(si.nPage); break;
    case SB_THUMBTRACK:    pos = si.nTrackPos; break;
    default:               return;
    }

    int maxPos = std::max(0, si.nMax - static_cast<int>(si.nPage) + 1);
    if (pos < 0) pos = 0;
    if (pos > maxPos) pos = maxPos;

    if (pos != m_scrollPos)
    {
        m_scrollPos = pos;
        SetScrollPos(hWnd, SB_VERT, m_scrollPos, TRUE);
        InvalidateRect(hWnd, nullptr, TRUE);
    }
}

void DataGenerator::OnMouseWheel(HWND hWnd, WPARAM wParam)
{
    int delta = GET_WHEEL_DELTA_WPARAM(wParam);
    WPARAM cmd = (delta > 0) ? MAKEWPARAM(SB_LINEUP, 0) : MAKEWPARAM(SB_LINEDOWN, 0);
    for (int i = 0; i < 3; ++i)
        OnVScroll(hWnd, cmd);
}

void DataGenerator::OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    RECT rc;
    GetClientRect(hWnd, &rc);

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
    HBITMAP oldBmp = static_cast<HBITMAP>(SelectObject(memDC, memBmp));

    HBRUSH bgBrush = CreateSolidBrush(RGB(250, 252, 251));
    FillRect(memDC, &rc, bgBrush);
    DeleteObject(bgBrush);

    // Заголовок
    RECT hdrRc = { 0, 0, rc.right, 44 };
    HBRUSH hdrBrush = CreateSolidBrush(RGB(22, 118, 86));
    FillRect(memDC, &hdrRc, hdrBrush);
    DeleteObject(hdrBrush);

    HFONT hFontTitle = CreateFontW(17, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HFONT hFontHead = CreateFontW(15, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HFONT hFontRow = CreateFontW(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        FIXED_PITCH | FF_MODERN, L"Consolas");

    SetBkMode(memDC, TRANSPARENT);
    HFONT oldFont = static_cast<HFONT>(SelectObject(memDC, hFontTitle));
    SetTextColor(memDC, RGB(255, 255, 255));

    wchar_t titleBuf[256];
    if (m_hasData)
    {
        swprintf(titleBuf, 256, L"Object2: %zu точок | X:[%ld..%ld], Y:[%ld..%ld] (Clipboard OK)",
            m_points.size(), m_params.xMin, m_params.xMax, m_params.yMin, m_params.yMax);
    }
    else
    {
        swprintf(titleBuf, 256, L"%s", L"Object2 — Очікування параметрів від Lab6...");
    }
    RECT tRc = { 12, 8, rc.right - 12, 38 };
    DrawTextW(memDC, titleBuf, -1, &tRc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    // Шапка таблиці
    RECT colHdrRc = { 0, 44, rc.right, HEADER_HEIGHT };
    HBRUSH colHdrBrush = CreateSolidBrush(RGB(228, 242, 236));
    FillRect(memDC, &colHdrRc, colHdrBrush);
    DeleteObject(colHdrBrush);

    SelectObject(memDC, hFontHead);
    SetTextColor(memDC, RGB(15, 70, 52));
    int c1 = 16;
    int c2 = rc.right / 3;
    int c3 = (rc.right * 2) / 3;
    TextOutW(memDC, c1, 50, L"№", 1);
    TextOutW(memDC, c2, 50, L"X", 1);
    TextOutW(memDC, c3, 50, L"Y", 1);

    // Лінія під шапкою
    HPEN sepPen = CreatePen(PS_SOLID, 1, RGB(170, 205, 190));
    HPEN oldPen = static_cast<HPEN>(SelectObject(memDC, sepPen));
    MoveToEx(memDC, 0, HEADER_HEIGHT - 1, nullptr);
    LineTo(memDC, rc.right, HEADER_HEIGHT - 1);

    // Рядки з точками
    SelectObject(memDC, hFontRow);
    int y = HEADER_HEIGHT + 2;
    HBRUSH altBrush = CreateSolidBrush(RGB(240, 247, 244));
    for (size_t i = static_cast<size_t>(m_scrollPos); i < m_points.size() && y < rc.bottom; ++i)
    {
        if (i % 2 == 1)
        {
            RECT rowRc = { 0, y, rc.right, y + ROW_HEIGHT };
            FillRect(memDC, &rowRc, altBrush);
        }
        SetTextColor(memDC, RGB(30, 41, 59));
        wchar_t sIdx[32], sX[32], sY[32];
        swprintf(sIdx, 32, L"%zu", i + 1);
        swprintf(sX, 32, L"%d", m_points[i].first);
        swprintf(sY, 32, L"%d", m_points[i].second);

        TextOutW(memDC, c1, y + 3, sIdx, static_cast<int>(wcslen(sIdx)));
        TextOutW(memDC, c2, y + 3, sX,   static_cast<int>(wcslen(sX)));
        TextOutW(memDC, c3, y + 3, sY,   static_cast<int>(wcslen(sY)));
        y += ROW_HEIGHT;
    }
    DeleteObject(altBrush);

    SelectObject(memDC, oldPen);
    DeleteObject(sepPen);
    SelectObject(memDC, oldFont);
    DeleteObject(hFontTitle);
    DeleteObject(hFontHead);
    DeleteObject(hFontRow);

    BitBlt(hdc, 0, 0, rc.right, rc.bottom, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);

    EndPaint(hWnd, &ps);
}
