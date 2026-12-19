#include "framework.h"
#include "rect_shape.h"

RectShape::RectShape() : m_noFill(false) {}

void RectShape::SetFromDrag(long xstart, long ystart, long xend, long yend)
{
    Set(2 * xstart - xend, 2 * ystart - yend, xend, yend);
}

const wchar_t* RectShape::GetName() const { return L"Прямокутник"; }
Shape* RectShape::Clone() const { return new RectShape(*this); }

void RectShape::Show(HDC hdc)
{
    if (m_isTrail)
    {
        HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Rectangle(hdc, xs1, ys1, xs2, ys2);
        SelectObject(hdc, hBrushOld);
        return;
    }

    HPEN hPen = m_isSelected
        ? CreatePen(PS_SOLID, 3, RGB(220, 38, 38))
        : CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);

    if (m_noFill)
    {
        HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Rectangle(hdc, xs1, ys1, xs2, ys2);
        SelectObject(hdc, hBrushOld);
    }
    else
    {
        HBRUSH hBrush = CreateSolidBrush(RGB(255, 255, 255));
        HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, hBrush);
        Rectangle(hdc, xs1, ys1, xs2, ys2);
        SelectObject(hdc, hBrushOld);
        DeleteObject(hBrush);
    }

    SelectObject(hdc, hPenOld);
    DeleteObject(hPen);
}
