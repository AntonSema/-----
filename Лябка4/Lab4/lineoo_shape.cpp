#include "framework.h"
#include "lineoo_shape.h"

const wchar_t* LineOOShape::GetName() const
{
    return L"Лінія з кружечками";
}

Shape* LineOOShape::Clone() const
{
    return new LineOOShape(*this);
}

void LineOOShape::Show(HDC hdc)
{
    long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;
    const long r = 8;

    // 1. Малюємо відрізок викликом методу Show базового класу LineShape
    Set(x1, y1, x2, y2);
    LineShape::Show(hdc);

    // 2. Малюємо кружечки на кінцях викликами Show базового класу EllipseShape
    Set(x1 - r, y1 - r, x1 + r, y1 + r);
    EllipseShape::Show(hdc);

    Set(x2 - r, y2 - r, x2 + r, y2 + r);
    EllipseShape::Show(hdc);

    // Відновлюємо вихідні координати об'єкта
    Set(x1, y1, x2, y2);
}
