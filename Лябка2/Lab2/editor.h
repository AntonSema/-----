#pragma once

// Базовий абстрактний клас редактора (згідно з методичкою, не змінюється)
class Editor
{
public:
    virtual ~Editor() = default;

    virtual void OnLBdown(HWND hWnd) = 0;
    virtual void OnLBup(HWND hWnd) = 0;
    virtual void OnMouseMove(HWND hWnd) = 0;
    virtual void OnPaint(HWND hWnd) = 0;
};
