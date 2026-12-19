#include "framework.h"
#include "line_shape.h"

const wchar_t* LineShape::GetName() const
{
    return L"Лінія";
}

Shape* LineShape::Clone() const
{
    return new LineShape(*this);
}

void LineShape::Show(HDC hdc)
{
    if (m_isTrail)
    {
        // Під час "гумового" сліду використовується пунктирне перо, вибране в MyEditor
        MoveToEx(hdc, xs1, ys1, NULL);
        LineTo(hdc, xs2, ys2);
        return;
    }

    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);

    MoveToEx(hdc, xs1, ys1, NULL);
    LineTo(hdc, xs2, ys2);

    SelectObject(hdc, hPenOld);
    DeleteObject(hPen);
}
