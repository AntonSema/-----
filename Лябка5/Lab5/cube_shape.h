#pragma once

#include "line_shape.h"
#include "rect_shape.h"

class CubeShape : public LineShape, public RectShape
{
public:
    CubeShape();
    void SetFromDrag(long xstart, long ystart, long xend, long yend) override;
    const wchar_t* GetName() const override;
    Shape* Clone() const override;
    void Show(HDC hdc) override;
};
