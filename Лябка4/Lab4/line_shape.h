#pragma once

#include "shape.h"

// Віртуальне успадкування Shape усуває ромбічну неоднозначність у LineOOShape та CubeShape
class LineShape : public virtual Shape
{
public:
    const wchar_t* GetName() const override;
    Shape* Clone() const override;
    void Show(HDC hdc) override;
};
