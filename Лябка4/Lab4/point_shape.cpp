#include "framework.h"
#include "point_shape.h"

bool PointShape::IsSingleClick() const
{
    return true;
}

const wchar_t* PointShape::GetName() const
{
    return L"Крапка";
}

Shape* PointShape::Clone() const
{
    return new PointShape(*this);
}

void PointShape::Show(HDC hdc)
{
    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HBRUSH hBrush = CreateSolidBrush(RGB(0, 0, 0));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, hBrush);

    Ellipse(hdc, xs1 - 2, ys1 - 2, xs1 + 2, ys1 + 2);

    SelectObject(hdc, hPenOld);
    SelectObject(hdc, hBrushOld);
    DeleteObject(hPen);
    DeleteObject(hBrush);
}
