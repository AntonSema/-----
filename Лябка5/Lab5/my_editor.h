#pragma once

#include "framework.h"
#include "shape.h"

// Callback-повідомлення про додавання нового об'єкта (для таблиці та запису у файл)
typedef void (*ShapeAddedCallback)(const wchar_t* name, long x1, long y1, long x2, long y2);

// Варіант Ж = 24 (парний): класична реалізація патерна Singleton для MyEditor
class MyEditor
{
private:
    static MyEditor* p_instance;

    static const int MAX_SHAPES = 125;
    Shape** pshape;
    int count;
    int selectedIndex;
    Shape* pCurrentShape;
    ShapeAddedCallback onAddedCb;

    long xstart, ystart, xend, yend;
    bool isDrawing;

    MyEditor();
    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;
    ~MyEditor();

    void EnsureArray();

public:
    static MyEditor* getInstance();
    static void destroyInstance();

    void SetOnShapeAddedCallback(ShapeAddedCallback cb);

    void Start(Shape* pShape, HWND hWnd);
    void OnLBdown(HWND hWnd);
    void OnLBup(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnPaint(HWND hWnd, HDC hdc);

    // Бонус 1, 2, 3: виділення, вилучення, додавання з файлу та перезбереження
    void SelectShape(int index, HWND hWnd);
    bool RemoveShape(int index, HWND hWnd);
    void AddLoadedShape(Shape* pShape);
    void ClearAll(HWND hWnd);

    int GetCount() const { return count; }
    Shape* GetShape(int index) const;
};
