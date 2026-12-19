#include "framework.h"
#include "my_editor.h"

MyEditor::MyEditor()
    : pshape(nullptr),
      count(0),
      pCurrentShape(nullptr),
      xstart(0),
      ystart(0),
      xend(0),
      yend(0),
      isDrawing(false) {}

MyEditor::~MyEditor()
{
    if (pshape != nullptr)
    {
        for (int i = 0; i < count; ++i)
        {
            delete pshape[i];
            pshape[i] = nullptr;
        }
        delete[] pshape;
        pshape = nullptr;
    }
    delete pCurrentShape;
    pCurrentShape = nullptr;
}

void MyEditor::EnsureArray()
{
    if (pshape == nullptr)
    {
        pshape = new Shape*[MAX_SHAPES];
        for (int i = 0; i < MAX_SHAPES; ++i)
        {
            pshape[i] = nullptr;
        }
    }
}

void MyEditor::Start(Shape* pShape, HWND hWnd)
{
    delete pCurrentShape;
    pCurrentShape = pShape;

    if (pCurrentShape != nullptr && hWnd != nullptr)
    {
        WCHAR title[128];
        wsprintfW(title, L"Lab4 — %s", pCurrentShape->GetName());
        SetWindowTextW(hWnd, title);
    }
}

void MyEditor::OnLBdown(HWND hWnd)
{
    if (pCurrentShape == nullptr) return;

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xstart = xend = pt.x;
    ystart = yend = pt.y;

    if (pCurrentShape->IsSingleClick())
    {
        EnsureArray();
        if (count < MAX_SHAPES)
        {
            Shape* obj = pCurrentShape->Clone();
            obj->SetTrail(false);
            obj->Set(xstart, ystart, xstart, ystart);
            pshape[count++] = obj;
            InvalidateRect(hWnd, NULL, TRUE);
        }
        isDrawing = false;
    }
    else
    {
        isDrawing = true;
    }
}

void MyEditor::OnMouseMove(HWND hWnd)
{
    if (!isDrawing || pCurrentShape == nullptr) return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);

    // Вимога ЛР4: пунктирний "гумовий" слід для ВСІХ фігур поліморфним викликом Show(hdc)
    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);

    pCurrentShape->SetTrail(true);

    // Стирання попереднього "гумового" сліду
    pCurrentShape->SetFromDrag(xstart, ystart, xend, yend);
    pCurrentShape->Show(hdc);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;

    // Малювання нового "гумового" сліду
    pCurrentShape->SetFromDrag(xstart, ystart, xend, yend);
    pCurrentShape->Show(hdc);

    pCurrentShape->SetTrail(false);

    SelectObject(hdc, hPenOld);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

void MyEditor::OnLBup(HWND hWnd)
{
    if (!isDrawing || pCurrentShape == nullptr) return;
    isDrawing = false;

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;

    EnsureArray();
    if (count < MAX_SHAPES)
    {
        Shape* obj = pCurrentShape->Clone();
        obj->SetTrail(false);
        obj->SetFromDrag(xstart, ystart, xend, yend);
        pshape[count++] = obj;
    }
    InvalidateRect(hWnd, NULL, TRUE);
}

void MyEditor::OnPaint(HWND hWnd, HDC hdc)
{
    (void)hWnd;
    if (pshape == nullptr) return;

    for (int i = 0; i < count; ++i)
    {
        if (pshape[i] != nullptr)
        {
            pshape[i]->SetTrail(false);
            pshape[i]->Show(hdc);
        }
    }
}
