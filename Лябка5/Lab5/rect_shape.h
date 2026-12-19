#pragma once

#include "shape.h"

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
