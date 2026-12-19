#pragma once

#include "framework.h"

// Абстрактний базовий клас геометричної фігури
class Shape
{
protected:
    long xs1, ys1, xs2, ys2;

public:
    Shape();
    virtual ~Shape() = default;

    void Set(long x1, long y1, long x2, long y2);
    virtual void Show(HDC hdc) = 0;
};

// Фігура: Крапка
class PointShape : public Shape
{
public:
    void Show(HDC hdc) override;
};

// Фігура: Лінія
class LineShape : public Shape
{
public:
    void Show(HDC hdc) override;
};

// Фігура: Прямокутник (варіант Ж = 25: чорний контур із білим заповненням)
class RectShape : public Shape
{
public:
    void Show(HDC hdc) override;
};

// Фігура: Еліпс (варіант Ж = 25: чорний контур без заповнення)
class EllipseShape : public Shape
{
public:
    void Show(HDC hdc) override;
};
