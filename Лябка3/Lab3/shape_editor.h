#pragma once

#include "editor.h"
#include "shape.h"

// Проміжний клас редактора геометричних фігур
class ShapeEditor : public Editor
{
protected:
    // Варіант Ж = 25 (25 mod 3 = 1): статичний масив на N = Ж + 100 = 125 елементів
    static const int MAX_SHAPES = 125;
    static Shape* pcshape[MAX_SHAPES];
    static int count;

    long xstart, ystart, xend, yend;
    bool isDrawing;

public:
    ShapeEditor();
    virtual ~ShapeEditor() = default;

    static void ClearShapes();

    void OnLBdown(HWND hWnd) override;
    void OnLBup(HWND hWnd) override;
    void OnMouseMove(HWND hWnd) override;
    void OnPaint(HWND hWnd) override;
};

// Конкретні класи-редактори для кожного типу фігури
class PointEditor : public ShapeEditor
{
public:
    void OnLBdown(HWND hWnd) override;
};

class LineEditor : public ShapeEditor
{
public:
    void OnLBup(HWND hWnd) override;
    void OnMouseMove(HWND hWnd) override;
};

class RectEditor : public ShapeEditor
{
public:
    void OnLBup(HWND hWnd) override;
    void OnMouseMove(HWND hWnd) override;
};

class EllipseEditor : public ShapeEditor
{
public:
    void OnLBup(HWND hWnd) override;
    void OnMouseMove(HWND hWnd) override;
};

// Інтерфейсний клас-фасад для головного модуля Lab3.cpp
class ShapeObjectsEditor
{
private:
    ShapeEditor* pse;

public:
    ShapeObjectsEditor();
    ~ShapeObjectsEditor();

    void StartPointEditor(HWND hWnd);
    void StartLineEditor(HWND hWnd);
    void StartRectEditor(HWND hWnd);
    void StartEllipseEditor(HWND hWnd);

    void OnLBdown(HWND hWnd);
    void OnLBup(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnPaint(HWND hWnd);
};
