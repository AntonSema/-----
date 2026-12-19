#include "framework.h"
#include "shape.h"

Shape::Shape() : xs1(0), ys1(0), xs2(0), ys2(0), m_isTrail(false), m_isSelected(false) {}

void Shape::Set(long x1, long y1, long x2, long y2)
{
    xs1 = x1;
    ys1 = y1;
    xs2 = x2;
    ys2 = y2;
}

void Shape::SetTrail(bool isTrail)
{
    m_isTrail = isTrail;
}

void Shape::SetSelected(bool isSelected)
{
    m_isSelected = isSelected;
}

void Shape::SetFromDrag(long xstart, long ystart, long xend, long yend)
{
    Set(xstart, ystart, xend, yend);
}

bool Shape::IsSingleClick() const
{
    return false;
}
