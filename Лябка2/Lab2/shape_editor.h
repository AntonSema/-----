#pragma once

// Попереднє оголошення внутрішнього базового класу редактора фігур
class ShapeEditor;

// Інтерфейсний клас модуля shape_editor для головного файлу Lab2.cpp
class ShapeObjectsEditor
{
private:
    ShapeEditor* pse; // Поліморфний вказівник на поточний редактор фігури

public:
    ShapeObjectsEditor();
    ~ShapeObjectsEditor();

    void StartPointEditor();
    void StartLineEditor();
    void StartRectEditor();
    void StartEllipseEditor();

    void OnLBdown(HWND hWnd);
    void OnLBup(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnPaint(HWND hWnd);
    void OnInitMenuPopup(HWND hWnd, WPARAM wParam);
};
