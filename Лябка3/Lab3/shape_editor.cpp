#include "framework.h"
#include "shape_editor.h"

// Ініціалізація статичного масиву вказівників Shape* (N = 125)
Shape* ShapeEditor::pcshape[ShapeEditor::MAX_SHAPES] = { nullptr };
int ShapeEditor::count = 0;

ShapeEditor::ShapeEditor()
    : xstart(0), ystart(0), xend(0), yend(0), isDrawing(false) {}

void ShapeEditor::ClearShapes()
{
    for (int i = 0; i < count; ++i)
    {
        delete pcshape[i];
        pcshape[i] = nullptr;
    }
    count = 0;
}

void ShapeEditor::OnLBdown(HWND hWnd)
{
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xstart = xend = pt.x;
    ystart = yend = pt.y;
    isDrawing = true;
}

void ShapeEditor::OnLBup(HWND hWnd)
{
    (void)hWnd;
    isDrawing = false;
}

void ShapeEditor::OnMouseMove(HWND hWnd)
{
    (void)hWnd;
}

void ShapeEditor::OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    for (int i = 0; i < count; ++i)
    {
        if (pcshape[i] != nullptr)
        {
            pcshape[i]->Show(hdc);
        }
    }

    EndPaint(hWnd, &ps);
}

// --- PointEditor ---
void PointEditor::OnLBdown(HWND hWnd)
{
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);

    if (count < MAX_SHAPES)
    {
        PointShape* p = new PointShape();
        p->Set(pt.x, pt.y, pt.x, pt.y);
        pcshape[count++] = p;
        InvalidateRect(hWnd, NULL, TRUE);
    }
}

// --- LineEditor ---
void LineEditor::OnMouseMove(HWND hWnd)
{
    if (!isDrawing) return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);
    // Варіант Ж = 25 (25 mod 4 = 1): суцільний червоний "гумовий" слід
    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);

    // Стирання попереднього сліду
    MoveToEx(hdc, xstart, ystart, NULL);
    LineTo(hdc, xend, yend);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;

    // Малювання нового сліду
    MoveToEx(hdc, xstart, ystart, NULL);
    LineTo(hdc, xend, yend);

    SelectObject(hdc, hPenOld);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

void LineEditor::OnLBup(HWND hWnd)
{
    if (!isDrawing) return;
    isDrawing = false;

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;

    if (count < MAX_SHAPES)
    {
        LineShape* p = new LineShape();
        p->Set(xstart, ystart, xend, yend);
        pcshape[count++] = p;
    }
    InvalidateRect(hWnd, NULL, TRUE);
}

// --- RectEditor (ввід від центру до одного з кутів: 25 mod 2 = 1) ---
void RectEditor::OnMouseMove(HWND hWnd)
{
    if (!isDrawing) return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);
    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    // Стирання попереднього прямокутника від центру
    Rectangle(hdc, 2 * xstart - xend, 2 * ystart - yend, xend, yend);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;

    // Малювання нового прямокутника від центру
    Rectangle(hdc, 2 * xstart - xend, 2 * ystart - yend, xend, yend);

    SelectObject(hdc, hPenOld);
    SelectObject(hdc, hBrushOld);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

void RectEditor::OnLBup(HWND hWnd)
{
    if (!isDrawing) return;
    isDrawing = false;

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;

    if (count < MAX_SHAPES)
    {
        RectShape* p = new RectShape();
        p->Set(2 * xstart - xend, 2 * ystart - yend, xend, yend);
        pcshape[count++] = p;
    }
    InvalidateRect(hWnd, NULL, TRUE);
}

// --- EllipseEditor (ввід по двом протилежним кутам: 25 mod 2 = 1) ---
void EllipseEditor::OnMouseMove(HWND hWnd)
{
    if (!isDrawing) return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);
    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    // Стирання попереднього еліпса
    Ellipse(hdc, xstart, ystart, xend, yend);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;

    // Малювання нового еліпса
    Ellipse(hdc, xstart, ystart, xend, yend);

    SelectObject(hdc, hPenOld);
    SelectObject(hdc, hBrushOld);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

void EllipseEditor::OnLBup(HWND hWnd)
{
    if (!isDrawing) return;
    isDrawing = false;

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;

    if (count < MAX_SHAPES)
    {
        EllipseShape* p = new EllipseShape();
        p->Set(xstart, ystart, xend, yend);
        pcshape[count++] = p;
    }
    InvalidateRect(hWnd, NULL, TRUE);
}

// --- ShapeObjectsEditor ---
ShapeObjectsEditor::ShapeObjectsEditor() : pse(nullptr) {}

ShapeObjectsEditor::~ShapeObjectsEditor()
{
    delete pse;
    pse = nullptr;
    ShapeEditor::ClearShapes();
}

void ShapeObjectsEditor::StartPointEditor(HWND hWnd)
{
    delete pse;
    pse = new PointEditor();
    // Варіант Ж = 25 (25 mod 2 = 1): позначка поточного режиму в заголовку вікна
    SetWindowTextW(hWnd, L"Lab3 — Крапка");
}

void ShapeObjectsEditor::StartLineEditor(HWND hWnd)
{
    delete pse;
    pse = new LineEditor();
    SetWindowTextW(hWnd, L"Lab3 — Лінія");
}

void ShapeObjectsEditor::StartRectEditor(HWND hWnd)
{
    delete pse;
    pse = new RectEditor();
    SetWindowTextW(hWnd, L"Lab3 — Прямокутник");
}

void ShapeObjectsEditor::StartEllipseEditor(HWND hWnd)
{
    delete pse;
    pse = new EllipseEditor();
    SetWindowTextW(hWnd, L"Lab3 — Еліпс");
}

void ShapeObjectsEditor::OnLBdown(HWND hWnd)
{
    if (pse) pse->OnLBdown(hWnd);
}

void ShapeObjectsEditor::OnLBup(HWND hWnd)
{
    if (pse) pse->OnLBup(hWnd);
}

void ShapeObjectsEditor::OnMouseMove(HWND hWnd)
{
    if (pse) pse->OnMouseMove(hWnd);
}

void ShapeObjectsEditor::OnPaint(HWND hWnd)
{
    if (pse)
    {
        pse->OnPaint(hWnd);
    }
    else
    {
        PAINTSTRUCT ps;
        BeginPaint(hWnd, &ps);
        EndPaint(hWnd, &ps);
    }
}
