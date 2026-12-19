#pragma once

#include "shape.h"

class PointShape : public virtual Shape
{
public:
    bool IsSingleClick() const override;
    const wchar_t* GetName() const override;
    Shape* Clone() const override;
    void Show(HDC hdc) override;
};
