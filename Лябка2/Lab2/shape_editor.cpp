#include "framework.h"
#include "resource.h"
#include "shape.h"
#include "editor.h"
#include "shape_editor.h"

// Розмір динамічного масиву за варіантом Ж = 24: N = Ж + 100 = 124
// Оскільки Ж mod 3 = 0, використовується динамічний масив Shape **pcshape
static const int MY_SHAPE_ARRAY_SIZE = 124;

// =========================================================================
// Проміжний базовий клас ShapeEditor (додає OnInitMenuPopup та спільні дані)
// =========================================================================
class ShapeEditor : public Editor
{
protected:
    static Shape** pcshape; // Динамічний масив вказівників на об'єкти Shape
    static int count;       // Поточна кількість створених фігур

    long xstart, ystart, xend, yend;
    bool isDrawing;

    static void AddShape(Shape* shape);
    static void CheckObjectsMenu(HWND hWnd, WPARAM wParam, UINT checkedItemId);

public:
    ShapeEditor();
    ~ShapeEditor() override = default;

    static void InitStorage();
    static void FreeStorage();
    static void PaintAll(HWND hWnd);

    void OnLBdown(HWND hWnd) override;
    void OnLBup(HWND hWnd) override;
    void OnMouseMove(HWND hWnd) override;
    void OnPaint(HWND hWnd) override;
    virtual void OnInitMenuPopup(HWND hWnd, WPARAM wParam);
};

Shape** ShapeEditor::pcshape = nullptr;
int ShapeEditor::count = 0;

ShapeEditor::ShapeEditor() : xstart(0), ystart(0), xend(0), yend(0), isDrawing(false) {}

void ShapeEditor::InitStorage()
{
    if (!pcshape)
    {
        pcshape = new Shape*[MY_SHAPE_ARRAY_SIZE];
        for (int i = 0; i < MY_SHAPE_ARRAY_SIZE; ++i)
        {
            pcshape[i] = nullptr;
        }
        count = 0;
    }
}

void ShapeEditor::FreeStorage()
{
    if (pcshape)
    {
        for (int i = 0; i < count; ++i)
        {
            delete pcshape[i];
            pcshape[i] = nullptr;
        }
        delete[] pcshape;
        pcshape = nullptr;
        count = 0;
    }
}

void ShapeEditor::AddShape(Shape* shape)
{
    if (!shape) return;
    if (pcshape && count < MY_SHAPE_ARRAY_SIZE)
    {
        pcshape[count++] = shape;
    }
    else
    {
        delete shape;
    }
}

void ShapeEditor::PaintAll(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    if (pcshape)
    {
        for (int i = 0; i < count; ++i)
        {
            if (pcshape[i])
            {
                pcshape[i]->Show(hdc); // Поліморфний виклик методу Show
            }
        }
    }

    EndPaint(hWnd, &ps);
}

void ShapeEditor::CheckObjectsMenu(HWND hWnd, WPARAM wParam, UINT checkedItemId)
{
    HMENU hMenu = GetMenu(hWnd);
    HMENU hSubMenu = GetSubMenu(hMenu, 1); // Підменю "Об'єкти" (індекс 1)
    if ((HMENU)wParam == hSubMenu)
    {
        CheckMenuItem(hSubMenu, IDM_POINT, MF_UNCHECKED);
        CheckMenuItem(hSubMenu, IDM_LINE, MF_UNCHECKED);
        CheckMenuItem(hSubMenu, IDM_RECT, MF_UNCHECKED);
        CheckMenuItem(hSubMenu, IDM_ELLIPSE, MF_UNCHECKED);
        if (checkedItemId != 0)
        {
            CheckMenuItem(hSubMenu, checkedItemId, MF_CHECKED);
        }
    }
}

void ShapeEditor::OnLBdown(HWND hWnd)
{
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xstart = xend = pt.x;
    ystart = yend = pt.y;
    isDrawing = true;
    SetCapture(hWnd);
}

void ShapeEditor::OnLBup(HWND hWnd)
{
    if (isDrawing)
    {
        isDrawing = false;
        ReleaseCapture();
    }
}

void ShapeEditor::OnMouseMove(HWND hWnd)
{
    UNREFERENCED_PARAMETER(hWnd);
}

void ShapeEditor::OnPaint(HWND hWnd)
{
    PaintAll(hWnd);
}

void ShapeEditor::OnInitMenuPopup(HWND hWnd, WPARAM wParam)
{
    CheckObjectsMenu(hWnd, wParam, 0);
}

// =========================================================================
// Похідні класи редакторів для кожної геометричної фігури
// =========================================================================

// --- 1. Редактор крапок ---
class PointEditor : public ShapeEditor
{
public:
    void OnLBdown(HWND hWnd) override
    {
        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hWnd, &pt);

        PointShape* shape = new PointShape();
        shape->Set(pt.x, pt.y, pt.x, pt.y);
        AddShape(shape);
        InvalidateRect(hWnd, nullptr, TRUE);
    }

    void OnLBup(HWND hWnd) override { UNREFERENCED_PARAMETER(hWnd); }

    void OnInitMenuPopup(HWND hWnd, WPARAM wParam) override
    {
        CheckObjectsMenu(hWnd, wParam, IDM_POINT);
    }
};

// --- 2. Редактор ліній (гумовий слід: Ж mod 4 = 0 -> суцільна чорна лінія) ---
class LineEditor : public ShapeEditor
{
private:
    void DrawRubberTrace(HDC hdc) const
    {
        MoveToEx(hdc, xstart, ystart, nullptr);
        LineTo(hdc, xend, yend);
    }

public:
    void OnMouseMove(HWND hWnd) override
    {
        if (!isDrawing) return;

        HDC hdc = GetDC(hWnd);
        SetROP2(hdc, R2_NOTXORPEN);
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);

        DrawRubberTrace(hdc); // Стираємо попередній слід

        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hWnd, &pt);
        xend = pt.x;
        yend = pt.y;

        DrawRubberTrace(hdc); // Малюємо новий слід

        SelectObject(hdc, hPenOld);
        DeleteObject(hPen);
        ReleaseDC(hWnd, hdc);
    }

    void OnLBup(HWND hWnd) override
    {
        if (!isDrawing) return;
        ShapeEditor::OnLBup(hWnd);

        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hWnd, &pt);

        LineShape* shape = new LineShape();
        shape->Set(xstart, ystart, pt.x, pt.y);
        AddShape(shape);
        InvalidateRect(hWnd, nullptr, TRUE);
    }

    void OnInitMenuPopup(HWND hWnd, WPARAM wParam) override
    {
        CheckObjectsMenu(hWnd, wParam, IDM_LINE);
    }
};

// --- 3. Редактор прямокутників (Ж mod 2 = 0 -> по двом протилежним кутам) ---
class RectEditor : public ShapeEditor
{
private:
    void DrawRubberTrace(HDC hdc) const
    {
        HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Rectangle(hdc, xstart, ystart, xend, yend);
        SelectObject(hdc, hBrushOld);
    }

public:
    void OnMouseMove(HWND hWnd) override
    {
        if (!isDrawing) return;

        HDC hdc = GetDC(hWnd);
        SetROP2(hdc, R2_NOTXORPEN);
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);

        DrawRubberTrace(hdc); // Стираємо попередній слід

        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hWnd, &pt);
        xend = pt.x;
        yend = pt.y;

        DrawRubberTrace(hdc); // Малюємо новий слід

        SelectObject(hdc, hPenOld);
        DeleteObject(hPen);
        ReleaseDC(hWnd, hdc);
    }

    void OnLBup(HWND hWnd) override
    {
        if (!isDrawing) return;
        ShapeEditor::OnLBup(hWnd);

        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hWnd, &pt);

        RectShape* shape = new RectShape();
        shape->Set(xstart, ystart, pt.x, pt.y);
        AddShape(shape);
        InvalidateRect(hWnd, nullptr, TRUE);
    }

    void OnInitMenuPopup(HWND hWnd, WPARAM wParam) override
    {
        CheckObjectsMenu(hWnd, wParam, IDM_RECT);
    }
};

// --- 4. Редактор еліпсів (Ж mod 2 = 0 -> від центру до одного з кутів) ---
class EllipseEditor : public ShapeEditor
{
private:
    void DrawRubberTrace(HDC hdc) const
    {
        long left = 2 * xstart - xend;
        long top = 2 * ystart - yend;
        HBRUSH hBrushOld = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Ellipse(hdc, left, top, xend, yend);
        SelectObject(hdc, hBrushOld);
    }

public:
    void OnMouseMove(HWND hWnd) override
    {
        if (!isDrawing) return;

        HDC hdc = GetDC(hWnd);
        SetROP2(hdc, R2_NOTXORPEN);
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);

        DrawRubberTrace(hdc); // Стираємо попередній слід

        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hWnd, &pt);
        xend = pt.x;
        yend = pt.y;

        DrawRubberTrace(hdc); // Малюємо новий слід

        SelectObject(hdc, hPenOld);
        DeleteObject(hPen);
        ReleaseDC(hWnd, hdc);
    }

    void OnLBup(HWND hWnd) override
    {
        if (!isDrawing) return;
        ShapeEditor::OnLBup(hWnd);

        POINT pt;
        GetCursorPos(&pt);
        ScreenToClient(hWnd, &pt);

        // Обчислення протилежного кута охоплюючого прямокутника від центру (xstart, ystart)
        long left = 2 * xstart - pt.x;
        long top = 2 * ystart - pt.y;

        EllipseShape* shape = new EllipseShape();
        shape->Set(left, top, pt.x, pt.y);
        AddShape(shape);
        InvalidateRect(hWnd, nullptr, TRUE);
    }

    void OnInitMenuPopup(HWND hWnd, WPARAM wParam) override
    {
        CheckObjectsMenu(hWnd, wParam, IDM_ELLIPSE);
    }
};

// =========================================================================
// Реалізація інтерфейсного класу ShapeObjectsEditor
// =========================================================================
ShapeObjectsEditor::ShapeObjectsEditor() : pse(nullptr)
{
    ShapeEditor::InitStorage();
}

ShapeObjectsEditor::~ShapeObjectsEditor()
{
    delete pse;
    pse = nullptr;
    ShapeEditor::FreeStorage();
}

void ShapeObjectsEditor::StartPointEditor()
{
    delete pse;
    pse = new PointEditor();
}

void ShapeObjectsEditor::StartLineEditor()
{
    delete pse;
    pse = new LineEditor();
}

void ShapeObjectsEditor::StartRectEditor()
{
    delete pse;
    pse = new RectEditor();
}

void ShapeObjectsEditor::StartEllipseEditor()
{
    delete pse;
    pse = new EllipseEditor();
}

void ShapeObjectsEditor::OnLBdown(HWND hWnd)
{
    if (pse) pse->OnLBdown(hWnd);
}

void ShapeObjectsEditor::OnLBup(HWND hWnd)
{
    if (pse) pse->OnLBup(hWnd);
}

void ShapeObjectsEditor::OnMouseMove(HWND hWnd)
{
    if (pse) pse->OnMouseMove(hWnd);
}

void ShapeObjectsEditor::OnPaint(HWND hWnd)
{
    if (pse)
    {
        pse->OnPaint(hWnd);
    }
    else
    {
        ShapeEditor::PaintAll(hWnd);
    }
}

void ShapeObjectsEditor::OnInitMenuPopup(HWND hWnd, WPARAM wParam)
{
    if (pse)
    {
        pse->OnInitMenuPopup(hWnd, wParam);
    }
}
