#pragma once

#include "framework.h"

// Єдиний абстрактний базовий клас ієрархії геометричних фігур
class Shape
{
protected:
    long xs1, ys1, xs2, ys2;
    bool m_isTrail;

public:
    Shape();
    virtual ~Shape() = default;

    void Set(long x1, long y1, long x2, long y2);
    void SetTrail(bool isTrail);

    // Встановлення координат за точками перетягування миші
    virtual void SetFromDrag(long xstart, long ystart, long xend, long yend);
    virtual bool IsSingleClick() const;
    virtual const wchar_t* GetName() const = 0;
    virtual Shape* Clone() const = 0;

    // Чисто віртуальний метод відображення фігури (та її "гумового" сліду)
    virtual void Show(HDC hdc) = 0;
};
