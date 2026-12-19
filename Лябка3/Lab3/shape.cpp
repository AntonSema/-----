#include "framework.h"
#include "shape.h"

Shape::Shape() : xs1(0), ys1(0), xs2(0), ys2(0) {}

void Shape::Set(long x1, long y1, long x2, long y2)
{
    xs1 = x1;
    ys1 = y1;
    xs2 = x2;
    ys2 = y2;
}

void PointShape::Show(HDC hdc)
{
    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HBRUSH hBrush = CreateSolidBrush(RGB(0, 0, 0));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, hBrush);

    // Малюємо крапку помітного розміру (діаметр 5 пікселів)
    Ellipse(hdc, xs1 - 2, ys1 - 2, xs1 + 2, ys1 + 2);

    SelectObject(hdc, hPenOld);
    SelectObject(hdc, hBrushOld);
    DeleteObject(hPen);
    DeleteObject(hBrush);
}

void LineShape::Show(HDC hdc)
{
    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);

    MoveToEx(hdc, xs1, ys1, NULL);
    LineTo(hdc, xs2, ys2);

    SelectObject(hdc, hPenOld);
    DeleteObject(hPen);
}

void RectShape::Show(HDC hdc)
{
    // Варіант Ж = 25 (25 mod 5 = 0): чорний контур із білим заповненням
    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HBRUSH hBrush = CreateSolidBrush(RGB(255, 255, 255));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, hBrush);

    Rectangle(hdc, xs1, ys1, xs2, ys2);

    SelectObject(hdc, hPenOld);
    SelectObject(hdc, hBrushOld);
    DeleteObject(hPen);
    DeleteObject(hBrush);
}

void EllipseShape::Show(HDC hdc)
{
    // Варіант Ж = 25 (25 mod 5 = 0): чорний контур еліпса без заповнення
    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    Ellipse(hdc, xs1, ys1, xs2, ys2);

    SelectObject(hdc, hPenOld);
    SelectObject(hdc, hBrushOld);
    DeleteObject(hPen);
}
