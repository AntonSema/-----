#pragma once

#include "line_shape.h"
#include "rect_shape.h"

// Каркас куба — строго через множинне успадкування від LineShape та RectShape
class CubeShape : public LineShape, public RectShape
{
public:
    CubeShape();
    void SetFromDrag(long xstart, long ystart, long xend, long yend) override;
    const wchar_t* GetName() const override;
    Shape* Clone() const override;
    void Show(HDC hdc) override;
};
