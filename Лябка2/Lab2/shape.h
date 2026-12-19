#pragma once

// Базовий абстрактний клас графічних об'єктів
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

// Похідний клас: Крапка
class PointShape : public Shape
{
public:
    void Show(HDC hdc) override;
};

// Похідний клас: Лінія
class LineShape : public Shape
{
public:
    void Show(HDC hdc) override;
};

// Похідний клас: Прямокутник (варіант Ж = 24: чорний контур без заповнення)
class RectShape : public Shape
{
public:
    void Show(HDC hdc) override;
};

// Похідний клас: Еліпс (варіант Ж = 24: чорний контур, сіре заповнення RGB(192,192,192))
class EllipseShape : public Shape
{
public:
    void Show(HDC hdc) override;
};
