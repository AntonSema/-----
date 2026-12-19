#include "framework.h"
#include "plotter.h"
#include <algorithm>
#include <sstream>
#include <cmath>
#include <cstdio>

GraphPlotter::GraphPlotter()
    : m_hWndCaller(nullptr)
    , m_params{ 0, 0, 10, 0, 10 }
    , m_hasData(false)
{
}

void GraphPlotter::SetCallerWindow(HWND hWndCaller)
{
    m_hWndCaller = hWndCaller;
}

void GraphPlotter::OnCreate(HWND hWnd)
{
    // Повідомляємо Lab6 свій HWND одразу після створення вікна (метод. посібник, с. 95)
    if (m_hWndCaller && IsWindow(m_hWndCaller))
    {
        PostMessageW(m_hWndCaller, WM_COMMAND, MSG_OBJ3_READY, reinterpret_cast<LPARAM>(hWnd));
    }
}

void GraphPlotter::OnCopyData(HWND hWnd, WPARAM wParam, LPARAM lParam)
{
    const COPYDATASTRUCT* cds = reinterpret_cast<const COPYDATASTRUCT*>(lParam);
    if (!cds || cds->dwData != COPYDATA_PLOT || cds->cbData < sizeof(long) * 5)
        return;

    m_hWndCaller = reinterpret_cast<HWND>(wParam);
    const long* p = static_cast<const long*>(cds->lpData);
    m_params.nPoint = p[0];
    m_params.xMin   = p[1];
    m_params.xMax   = p[2];
    m_params.yMin   = p[3];
    m_params.yMax   = p[4];

    LoadFromClipboardAndSort(hWnd);
}

void GraphPlotter::LoadFromClipboardAndSort(HWND hWnd)
{
    m_points.clear();
    static constexpr long BUF_SIZE = 65536;
    std::vector<char> buf(BUF_SIZE, '\0');

    long got = GetTextFromClipboard(hWnd, buf.data(), BUF_SIZE);
    if (got > 0)
    {
        std::istringstream iss(buf.data());
        std::string line;
        while (std::getline(iss, line))
        {
            int x = 0, y = 0;
            std::istringstream ls(line);
            if (ls >> x >> y)
            {
                m_points.emplace_back(x, y);
            }
        }
    }

    // Сортуємо точки в порядку зростання X (вимога Таблиці 6.1, варіант 0)
    std::stable_sort(m_points.begin(), m_points.end(),
        [](const std::pair<int, int>& a, const std::pair<int, int>& b)
        {
            if (a.first != b.first) return a.first < b.first;
            return a.second < b.second;
        });

    m_hasData = !m_points.empty();
    InvalidateRect(hWnd, nullptr, TRUE);

    // Повідомляємо Lab6 про завершення побудови графіка
    if (m_hWndCaller && IsWindow(m_hWndCaller))
    {
        PostMessageW(m_hWndCaller, WM_COMMAND, MSG_OBJ3_DONE, reinterpret_cast<LPARAM>(hWnd));
    }
}

void GraphPlotter::OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    RECT rc;
    GetClientRect(hWnd, &rc);

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
    HBITMAP oldBmp = static_cast<HBITMAP>(SelectObject(memDC, memBmp));

    HBRUSH bgBrush = CreateSolidBrush(RGB(252, 252, 255));
    FillRect(memDC, &rc, bgBrush);
    DeleteObject(bgBrush);

    // Верхня смуга заголовка
    RECT hdrRc = { 0, 0, rc.right, 44 };
    HBRUSH hdrBrush = CreateSolidBrush(RGB(91, 58, 146));
    FillRect(memDC, &hdrRc, hdrBrush);
    DeleteObject(hdrBrush);

    HFONT hFontTitle = CreateFontW(17, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HFONT hFontAxis = CreateFontW(14, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HFONT hFontTick = CreateFontW(13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

    SetBkMode(memDC, TRANSPARENT);
    HFONT oldFont = static_cast<HFONT>(SelectObject(memDC, hFontTitle));
    SetTextColor(memDC, RGB(255, 255, 255));

    wchar_t titleBuf[256];
    if (m_hasData)
    {
        swprintf(titleBuf, 256, L"Object3: Графік y = f(x)  |  Точок: %zu  |  X:[%ld..%ld], Y:[%ld..%ld]",
            m_points.size(), m_params.xMin, m_params.xMax, m_params.yMin, m_params.yMax);
    }
    else
    {
        swprintf(titleBuf, 256, L"%s", L"Object3 — Очікування даних із Clipboard Windows...");
    }
    RECT tRc = { 12, 8, rc.right - 12, 38 };
    DrawTextW(memDC, titleBuf, -1, &tRc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

    if (m_hasData && rc.right > 160 && rc.bottom > 160)
    {
        const int padL = 64;
        const int padR = 36;
        const int padT = 68;
        const int padB = 48;
        const int plotW = rc.right - padL - padR;
        const int plotH = rc.bottom - padT - padB;

        // Межі координат
        double minX = static_cast<double>(m_params.xMin);
        double maxX = static_cast<double>(m_params.xMax);
        double minY = static_cast<double>(m_params.yMin);
        double maxY = static_cast<double>(m_params.yMax);

        for (const auto& pt : m_points)
        {
            if (pt.first < minX) minX = pt.first;
            if (pt.first > maxX) maxX = pt.first;
            if (pt.second < minY) minY = pt.second;
            if (pt.second > maxY) maxY = pt.second;
        }
        if (maxX <= minX) maxX = minX + 1.0;
        if (maxY <= minY) maxY = minY + 1.0;

        auto mapX = [&](double x) -> int {
            return padL + static_cast<int>(std::round(((x - minX) / (maxX - minX)) * plotW));
        };
        auto mapY = [&](double y) -> int {
            return padT + plotH - static_cast<int>(std::round(((y - minY) / (maxY - minY)) * plotH));
        };

        // Поле побудови графіка
        RECT plotRc = { padL, padT, padL + plotW, padT + plotH };
        HBRUSH plotBg = CreateSolidBrush(RGB(255, 255, 255));
        FillRect(memDC, &plotRc, plotBg);
        DeleteObject(plotBg);

        // Сітка (8 поділок по X та 6 по Y)
        HPEN gridPen = CreatePen(PS_DOT, 1, RGB(215, 222, 234));
        HPEN oldPen = static_cast<HPEN>(SelectObject(memDC, gridPen));
        const int nTicksX = 8;
        const int nTicksY = 6;

        SelectObject(memDC, hFontTick);
        SetTextColor(memDC, RGB(71, 85, 105));

        for (int i = 0; i <= nTicksX; ++i)
        {
            double vx = minX + (maxX - minX) * i / nTicksX;
            int sx = mapX(vx);
            MoveToEx(memDC, sx, padT, nullptr);
            LineTo(memDC, sx, padT + plotH);

            wchar_t lbl[32];
            swprintf(lbl, 32, L"%.0f", vx);
            RECT lr = { sx - 28, padT + plotH + 6, sx + 28, padT + plotH + 24 };
            DrawTextW(memDC, lbl, -1, &lr, DT_CENTER | DT_TOP | DT_SINGLELINE);
        }

        for (int j = 0; j <= nTicksY; ++j)
        {
            double vy = minY + (maxY - minY) * j / nTicksY;
            int sy = mapY(vy);
            MoveToEx(memDC, padL, sy, nullptr);
            LineTo(memDC, padL + plotW, sy);

            wchar_t lbl[32];
            swprintf(lbl, 32, L"%.0f", vy);
            RECT lr = { 4, sy - 9, padL - 8, sy + 9 };
            DrawTextW(memDC, lbl, -1, &lr, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        }

        // Рамка поля графіка
        HPEN framePen = CreatePen(PS_SOLID, 1, RGB(148, 163, 184));
        SelectObject(memDC, framePen);
        HBRUSH nullBrush = static_cast<HBRUSH>(GetStockObject(NULL_BRUSH));
        HBRUSH oldBrush = static_cast<HBRUSH>(SelectObject(memDC, nullBrush));
        Rectangle(memDC, padL, padT, padL + plotW + 1, padT + plotH + 1);

        // Координатні осі OX та OY зі стрілками (через 0, якщо 0 у діапазоні, інакше по краю)
        int axisY = (minY <= 0.0 && maxY >= 0.0) ? mapY(0.0) : (padT + plotH);
        int axisX = (minX <= 0.0 && maxX >= 0.0) ? mapX(0.0) : padL;

        HPEN axisPen = CreatePen(PS_SOLID, 2, RGB(30, 41, 59));
        SelectObject(memDC, axisPen);

        // Вісь OX + стрілка
        MoveToEx(memDC, padL, axisY, nullptr);
        LineTo(memDC, padL + plotW + 14, axisY);
        MoveToEx(memDC, padL + plotW + 7, axisY - 4, nullptr);
        LineTo(memDC, padL + plotW + 14, axisY);
        LineTo(memDC, padL + plotW + 7, axisY + 4);

        // Вісь OY + стрілка
        MoveToEx(memDC, axisX, padT + plotH, nullptr);
        LineTo(memDC, axisX, padT - 14);
        MoveToEx(memDC, axisX - 4, padT - 7, nullptr);
        LineTo(memDC, axisX, padT - 14);
        LineTo(memDC, axisX + 4, padT - 7);

        // Підписи осей X та Y
        SelectObject(memDC, hFontAxis);
        SetTextColor(memDC, RGB(15, 23, 42));
        TextOutW(memDC, padL + plotW + 16, axisY - 9, L"X", 1);
        TextOutW(memDC, axisX + 8, padT - 18, L"Y", 1);

        // Ламана лінія графіка y = f(x) через відсортовані за X точки
        HPEN linePen = CreatePen(PS_SOLID, 2, RGB(37, 99, 235));
        SelectObject(memDC, linePen);
        for (size_t i = 0; i < m_points.size(); ++i)
        {
            int px = mapX(m_points[i].first);
            int py = mapY(m_points[i].second);
            if (i == 0)
                MoveToEx(memDC, px, py, nullptr);
            else
                LineTo(memDC, px, py);
        }

        // Маркери точок
        HPEN ptPen = CreatePen(PS_SOLID, 1, RGB(30, 64, 175));
        HBRUSH ptBrush = CreateSolidBrush(RGB(239, 68, 68));
        SelectObject(memDC, ptPen);
        SelectObject(memDC, ptBrush);
        SelectObject(memDC, hFontTick);
        SetTextColor(memDC, RGB(30, 41, 59));

        const int r = (m_points.size() <= 40) ? 4 : 3;
        for (size_t i = 0; i < m_points.size(); ++i)
        {
            int px = mapX(m_points[i].first);
            int py = mapY(m_points[i].second);
            Ellipse(memDC, px - r, py - r, px + r + 1, py + r + 1);

            // Якщо точок небагато (<= 16), підписуємо координати (x;y)
            if (m_points.size() <= 16)
            {
                wchar_t ptLbl[32];
                swprintf(ptLbl, 32, L"(%d;%d)", m_points[i].first, m_points[i].second);
                TextOutW(memDC, px + 6, py - 14, ptLbl, static_cast<int>(wcslen(ptLbl)));
            }
        }

        SelectObject(memDC, oldBrush);
        SelectObject(memDC, oldPen);
        DeleteObject(ptBrush);
        DeleteObject(ptPen);
        DeleteObject(linePen);
        DeleteObject(axisPen);
        DeleteObject(framePen);
        DeleteObject(gridPen);
    }

    SelectObject(memDC, oldFont);
    DeleteObject(hFontTitle);
    DeleteObject(hFontAxis);
    DeleteObject(hFontTick);

    BitBlt(hdc, 0, 0, rc.right, rc.bottom, memDC, 0, 0, SRCCOPY);
    SelectObject(memDC, oldBmp);
    DeleteObject(memBmp);
    DeleteDC(memDC);

    EndPaint(hWnd, &ps);
}
