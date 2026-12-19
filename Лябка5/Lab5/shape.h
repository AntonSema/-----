#pragma once

#include "framework.h"

// Абстрактний базовий клас геометричної фігури
class Shape
{
protected:
    long xs1, ys1, xs2, ys2;
    bool m_isTrail;
    bool m_isSelected;

public:
    Shape();
    virtual ~Shape() = default;

    void Set(long x1, long y1, long x2, long y2);
    void SetTrail(bool isTrail);
    void SetSelected(bool isSelected);

    long GetX1() const { return xs1; }
    long GetY1() const { return ys1; }
    long GetX2() const { return xs2; }
    long GetY2() const { return ys2; }

    virtual void SetFromDrag(long xstart, long ystart, long xend, long yend);
    virtual bool IsSingleClick() const;
    virtual const wchar_t* GetName() const = 0;
    virtual Shape* Clone() const = 0;
    virtual void Show(HDC hdc) = 0;
};
