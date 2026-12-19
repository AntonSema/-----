#pragma once

#include "shape.h"

// Еліпс (стиль із ЛР3: ввід по протилежним кутам, чорний контур без заповнення)
class EllipseShape : public virtual Shape
{
public:
    const wchar_t* GetName() const override;
    Shape* Clone() const override;
    void Show(HDC hdc) override;
};
