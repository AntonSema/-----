#pragma once

#include "line_shape.h"
#include "ellipse_shape.h"

// Лінія з кружечками на кінцях — строго через множинне успадкування
class LineOOShape : public LineShape, public EllipseShape
{
public:
    const wchar_t* GetName() const override;
    Shape* Clone() const override;
    void Show(HDC hdc) override;
};
