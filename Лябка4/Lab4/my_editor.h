#pragma once

#include "framework.h"
#include "shape.h"

// Рефакторинг ЛР4: єдиний клас редактора з Dependency Injection (Start(Shape*))
// Клас залежить ТІЛЬКИ від абстракції Shape і не потребує змін при додаванні нових фігур
class MyEditor
{
private:
    static const int MAX_SHAPES = 125;
    Shape** pshape;         // Динамічний масив вказівників Shape* (створюється по мірі потреби)
    int count;
    Shape* pCurrentShape;   // Прототип поточного типу фігури (впроваджується через Start)

    long xstart, ystart, xend, yend;
    bool isDrawing;

    void EnsureArray();

public:
    MyEditor();
    ~MyEditor();

    void Start(Shape* pShape, HWND hWnd);
    void OnLBdown(HWND hWnd);
    void OnLBup(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnPaint(HWND hWnd, HDC hdc);
};
