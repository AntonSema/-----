#pragma once

#include "shape.h"

// Прямокутник (стиль із ЛР3: ввід від центру, чорний контур із білим заповненням)
class RectShape : public virtual Shape
{
protected:
    bool m_noFill;

public:
    RectShape();
    void SetFromDrag(long xstart, long ystart, long xend, long yend) override;
    const wchar_t* GetName() const override;
    Shape* Clone() const override;
    void Show(HDC hdc) override;
};
