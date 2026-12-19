#include "framework.h"
#include "cube_shape.h"

CubeShape::CubeShape()
{
    // Каркас куба прозорий, щоб було видно всі 12 ребер
    m_noFill = true;
}

void CubeShape::SetFromDrag(long xstart, long ystart, long xend, long yend)
{
    Set(xstart, ystart, xend, yend);
}

const wchar_t* CubeShape::GetName() const
{
    return L"Каркас куба";
}

Shape* CubeShape::Clone() const
{
    return new CubeShape(*this);
}

void CubeShape::Show(HDC hdc)
{
    long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;
    long dx = (x2 - x1) / 3;
    long dy = -(y2 - y1) / 3;

    // 1. Передня грань — виклик RectShape::Show
    Set(x1, y1, x2, y2);
    RectShape::Show(hdc);

    // 2. Задня грань — виклик RectShape::Show зі зміщенням (dx, dy)
    Set(x1 + dx, y1 + dy, x2 + dx, y2 + dy);
    RectShape::Show(hdc);

    // 3. Чотири ребра, що з'єднують грані — виклики LineShape::Show
    Set(x1, y1, x1 + dx, y1 + dy);
    LineShape::Show(hdc);

    Set(x2, y1, x2 + dx, y1 + dy);
    LineShape::Show(hdc);

    Set(x2, y2, x2 + dx, y2 + dy);
    LineShape::Show(hdc);

    Set(x1, y2, x1 + dx, y2 + dy);
    LineShape::Show(hdc);

    // Відновлюємо вихідні координати
    Set(x1, y1, x2, y2);
}
