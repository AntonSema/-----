#include "framework.h"
#include "my_editor.h"

MyEditor* MyEditor::p_instance = nullptr;

MyEditor::MyEditor()
    : pshape(nullptr),
      count(0),
      selectedIndex(-1),
      pCurrentShape(nullptr),
      onAddedCb(nullptr),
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

MyEditor* MyEditor::getInstance()
{
    if (p_instance == nullptr)
    {
        p_instance = new MyEditor();
    }
    return p_instance;
}

void MyEditor::destroyInstance()
{
    delete p_instance;
    p_instance = nullptr;
}

void MyEditor::SetOnShapeAddedCallback(ShapeAddedCallback cb)
{
    onAddedCb = cb;
}

void MyEditor::EnsureArray()
{
    if (pshape == nullptr)
    {
        pshape = new Shape*[MAX_SHAPES];
        for (int i = 0; i < MAX_SHAPES; ++i) pshape[i] = nullptr;
    }
}

void MyEditor::Start(Shape* pShape, HWND hWnd)
{
    delete pCurrentShape;
    pCurrentShape = pShape;

    if (pCurrentShape != nullptr && hWnd != nullptr)
    {
        WCHAR title[128];
        wsprintfW(title, L"Lab5 — %s", pCurrentShape->GetName());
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
            obj->SetSelected(false);
            obj->Set(xstart, ystart, xstart, ystart);
            pshape[count++] = obj;
            if (onAddedCb)
            {
                onAddedCb(obj->GetName(), obj->GetX1(), obj->GetY1(), obj->GetX2(), obj->GetY2());
            }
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
    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 0));
    HPEN hPenOld = (HPEN)SelectObject(hdc, hPen);

    pCurrentShape->SetTrail(true);
    pCurrentShape->SetFromDrag(xstart, ystart, xend, yend);
    pCurrentShape->Show(hdc);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    xend = pt.x;
    yend = pt.y;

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
        obj->SetSelected(false);
        obj->SetFromDrag(xstart, ystart, xend, yend);
        pshape[count++] = obj;
        if (onAddedCb)
        {
            onAddedCb(obj->GetName(), obj->GetX1(), obj->GetY1(), obj->GetX2(), obj->GetY2());
        }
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
            pshape[i]->SetSelected(i == selectedIndex);
            pshape[i]->Show(hdc);
        }
    }
}

void MyEditor::SelectShape(int index, HWND hWnd)
{
    selectedIndex = (index >= 0 && index < count) ? index : -1;
    if (hWnd) InvalidateRect(hWnd, NULL, TRUE);
}

bool MyEditor::RemoveShape(int index, HWND hWnd)
{
    if (pshape == nullptr || index < 0 || index >= count) return false;

    delete pshape[index];
    for (int i = index; i < count - 1; ++i)
    {
        pshape[i] = pshape[i + 1];
    }
    pshape[count - 1] = nullptr;
    --count;

    if (selectedIndex == index) selectedIndex = -1;
    else if (selectedIndex > index) --selectedIndex;

    if (hWnd) InvalidateRect(hWnd, NULL, TRUE);
    return true;
}

void MyEditor::AddLoadedShape(Shape* pShape)
{
    if (pShape == nullptr) return;
    EnsureArray();
    if (count < MAX_SHAPES)
    {
        pShape->SetTrail(false);
        pShape->SetSelected(false);
        pshape[count++] = pShape;
    }
    else
    {
        delete pShape;
    }
}

void MyEditor::ClearAll(HWND hWnd)
{
    if (pshape != nullptr)
    {
        for (int i = 0; i < count; ++i)
        {
            delete pshape[i];
            pshape[i] = nullptr;
        }
    }
    count = 0;
    selectedIndex = -1;
    if (hWnd) InvalidateRect(hWnd, NULL, TRUE);
}

Shape* MyEditor::GetShape(int index) const
{
    if (pshape == nullptr || index < 0 || index >= count) return nullptr;
    return pshape[index];
}
