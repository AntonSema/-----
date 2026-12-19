#include "framework.h"
#include "ellipse_shape.h"

const wchar_t* EllipseShape::GetName() const { return L"Еліпс"; }
Shape* EllipseShape::Clone() const { return new EllipseShape(*this); }

void EllipseShape::Show(HDC hdc)
{
    if (m_isTrail)
    {
        HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Ellipse(hdc, xs1, ys1, xs2, ys2);
        SelectObject(hdc, hBrushOld);
        return;
    }

    HPEN hPen = m_isSelected
        ? CreatePen(PS_SOLID, 3, RGB(220, 38, 38))
        : CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    Ellipse(hdc, xs1, ys1, xs2, ys2);

    SelectObject(hdc, hPenOld);
    SelectObject(hdc, hBrushOld);
    DeleteObject(hPen);
}
