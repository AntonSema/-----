#include "framework.h"
#include "point_shape.h"

bool PointShape::IsSingleClick() const { return true; }
const wchar_t* PointShape::GetName() const { return L"Крапка"; }
Shape* PointShape::Clone() const { return new PointShape(*this); }

void PointShape::Show(HDC hdc)
{
    COLORREF col = m_isSelected ? RGB(220, 38, 38) : RGB(0, 0, 0);
    int r = m_isSelected ? 4 : 2;
    HPEN hPen = CreatePen(PS_SOLID, 1, col);
    HBRUSH hBrush = CreateSolidBrush(col);
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, hBrush);

    Ellipse(hdc, xs1 - r, ys1 - r, xs1 + r, ys1 + r);

    SelectObject(hdc, hPenOld);
    SelectObject(hdc, hBrushOld);
    DeleteObject(hPen);
    DeleteObject(hBrush);
}
