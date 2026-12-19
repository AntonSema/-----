#pragma once

#include "shape.h"

class EllipseShape : public virtual Shape
{
public:
    const wchar_t* GetName() const override;
    Shape* Clone() const override;
    void Show(HDC hdc) override;
};
