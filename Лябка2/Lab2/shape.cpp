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

// Крапка відображається функцією SetPixel (3x3 пікселі для чіткої видимості на екрані)
void PointShape::Show(HDC hdc)
{
    const COLORREF black = RGB(0, 0, 0);
    for (int dx = -1; dx <= 1; ++dx)
    {
        for (int dy = -1; dy <= 1; ++dy)
        {
            SetPixel(hdc, xs1 + dx, ys1 + dy, black);
        }
    }
}

// Відрізок прямої лінії
void LineShape::Show(HDC hdc)
{
    MoveToEx(hdc, xs1, ys1, nullptr);
    LineTo(hdc, xs2, ys2);
}

// Прямокутник: Ж mod 5 = 4 -> чорний контур без заповнення
void RectShape::Show(HDC hdc)
{
    HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);

    Rectangle(hdc, xs1, ys1, xs2, ys2);

    SelectObject(hdc, hPenOld);
    SelectObject(hdc, hBrushOld);
    DeleteObject(hPen);
}

// Еліпс: Ж mod 5 = 4 (кольорове заповнення), Ж mod 6 = 0 -> сірий RGB(192, 192, 192)
void EllipseShape::Show(HDC hdc)
{
    HBRUSH hBrush = CreateSolidBrush(RGB(192, 192, 192));
    HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, hBrush);
    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);

    Ellipse(hdc, xs1, ys1, xs2, ys2);

    SelectObject(hdc, hPenOld);
    SelectObject(hdc, hBrushOld);
    DeleteObject(hPen);
    DeleteObject(hBrush);
}
