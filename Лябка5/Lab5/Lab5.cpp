#include "framework.h"
#include "Lab5.h"
#include "my_editor.h"
#include "my_table.h"
#include "toolbar.h"
#include "point_shape.h"
#include "line_shape.h"
#include "rect_shape.h"
#include "ellipse_shape.h"
#include "lineoo_shape.h"
#include "cube_shape.h"

#include <fstream>
#include <sstream>
#include <string>

#pragma comment(lib, "comctl32.lib")

#define MAX_LOADSTRING 100
static const char* DATA_FILE_NAME = "shapes_data.txt";

// Глобальні змінні
HINSTANCE hInst;
HWND hMainWnd = NULL;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

MyToolBar toolbar;
MyTable table;

// --- Допоміжні функції UTF-8 для збереження та завантаження файлу ---
static std::string WideToUtf8(const wchar_t* wstr)
{
    if (!wstr || !wstr[0]) return "";
    int len = WideCharToMultiByte(CP_UTF8, 0, wstr, -1, nullptr, 0, nullptr, nullptr);
    if (len <= 1) return "";
    std::string out(len - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, wstr, -1, &out[0], len, nullptr, nullptr);
    return out;
}

static std::wstring Utf8ToWide(const std::string& str)
{
    if (str.empty()) return L"";
    int len = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, nullptr, 0);
    if (len <= 1) return L"";
    std::wstring out(len - 1, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, &out[0], len);
    return out;
}

static void AppendShapeToFile(const wchar_t* name, long x1, long y1, long x2, long y2)
{
    std::ofstream fout(DATA_FILE_NAME, std::ios::out | std::ios::app);
    if (fout.is_open())
    {
        fout << WideToUtf8(name) << "\t" << x1 << "\t" << y1 << "\t" << x2 << "\t" << y2 << "\n";
    }
}

static void RewriteAllShapesToFile()
{
    MyEditor* ped = MyEditor::getInstance();
    std::ofstream fout(DATA_FILE_NAME, std::ios::out | std::ios::trunc);
    if (!fout.is_open()) return;

    int n = ped->GetCount();
    for (int i = 0; i < n; ++i)
    {
        Shape* s = ped->GetShape(i);
        if (s)
        {
            fout << WideToUtf8(s->GetName()) << "\t"
                 << s->GetX1() << "\t" << s->GetY1() << "\t"
                 << s->GetX2() << "\t" << s->GetY2() << "\n";
        }
    }
}

// Фабрика створення фігури за назвою рядка з файлу (Бонус 3)
static Shape* CreateShapeByName(const std::wstring& name)
{
    if (name == L"Крапка" || name == L"Точка") return new PointShape();
    if (name == L"Лінія") return new LineShape();
    if (name == L"Прямокутник") return new RectShape();
    if (name == L"Еліпс") return new EllipseShape();
    if (name == L"Лінія з кружечками") return new LineOOShape();
    if (name == L"Каркас куба") return new CubeShape();
    return nullptr;
}

static void LoadShapesFromFile(HWND hWnd)
{
    std::ifstream fin(DATA_FILE_NAME);
    if (!fin.is_open())
    {
        MessageBoxW(hWnd, L"Файл shapes_data.txt не знайдено у поточній папці.", L"Завантаження файлу", MB_ICONINFORMATION | MB_OK);
        return;
    }

    MyEditor* ped = MyEditor::getInstance();
    ped->ClearAll(hWnd);
    table.Clear();

    std::string line;
    int loaded = 0;
    while (std::getline(fin, line))
    {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string nameUtf8, sx1, sy1, sx2, sy2;
        if (!std::getline(ss, nameUtf8, '\t')) continue;
        if (!std::getline(ss, sx1, '\t')) continue;
        if (!std::getline(ss, sy1, '\t')) continue;
        if (!std::getline(ss, sx2, '\t')) continue;
        if (!std::getline(ss, sy2, '\t')) continue;

        std::wstring wname = Utf8ToWide(nameUtf8);
        Shape* s = CreateShapeByName(wname);
        if (s)
        {
            long x1 = atol(sx1.c_str());
            long y1 = atol(sy1.c_str());
            long x2 = atol(sx2.c_str());
            long y2 = atol(sy2.c_str());
            s->Set(x1, y1, x2, y2);
            ped->AddLoadedShape(s);
            table.Add(s->GetName(), x1, y1, x2, y2);
            ++loaded;
        }
    }

    InvalidateRect(hWnd, NULL, TRUE);
    WCHAR msg[128];
    wsprintfW(msg, L"Завантажено об’єктів із shapes_data.txt: %d", loaded);
    MessageBoxW(hWnd, msg, L"Завантаження завершено", MB_ICONINFORMATION | MB_OK);
}

// --- Callback-функції зв'язку між MyEditor та незалежним модулем MyTable ---
static void OnShapeAdded(const wchar_t* name, long x1, long y1, long x2, long y2)
{
    table.Add(name, x1, y1, x2, y2);
    AppendShapeToFile(name, x1, y1, x2, y2);
}

static void OnTableRowSelected(int index)
{
    MyEditor::getInstance()->SelectShape(index, hMainWnd);
}

static void OnTableRowDeleted(int index)
{
    if (MyEditor::getInstance()->RemoveShape(index, hMainWnd))
    {
        table.RemoveRow(index);
        RewriteAllShapesToFile();
    }
}

// Прототипи функцій модуля
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                      _In_opt_ HINSTANCE hPrevInstance,
                      _In_ LPWSTR lpCmdLine,
                      _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    INITCOMMONCONTROLSEX icex = {};
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_BAR_CLASSES | ICC_LISTVIEW_CLASSES;
    InitCommonControlsEx(&icex);
    InitCommonControls();

    if (LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING) == 0)
        lstrcpyW(szTitle, L"Lab5");
    if (LoadStringW(hInstance, IDC_LAB5, szWindowClass, MAX_LOADSTRING) == 0)
        lstrcpyW(szWindowClass, L"LAB5CLASS");

    if (!MyRegisterClass(hInstance))
    {
        MessageBoxW(nullptr, L"Помилка реєстрації класу вікна.", L"Lab5 — Помилка", MB_ICONERROR | MB_OK);
        return FALSE;
    }

    if (!InitInstance(hInstance, nCmdShow))
        return FALSE;

    MSG msg;
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!table.HandleDialogMessage(&msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int)msg.wParam;
}

ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex = {};
    wcex.cbSize         = sizeof(WNDCLASSEXW);
    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_LAB5));
    if (!wcex.hIcon) wcex.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wcex.hCursor        = LoadCursorW(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName   = FindResourceW(hInstance, MAKEINTRESOURCEW(IDC_LAB5), RT_MENU)
                            ? MAKEINTRESOURCEW(IDC_LAB5) : nullptr;
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIconW(wcex.hInstance, MAKEINTRESOURCEW(IDI_SMALL));
    if (!wcex.hIconSm) wcex.hIconSm = wcex.hIcon;

    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance;

    HWND hWnd = CreateWindowW(
        szWindowClass,
        szTitle,
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, 0, 960, 650,
        nullptr, nullptr, hInstance, nullptr);

    if (!hWnd)
    {
        WCHAR buf[128];
        wsprintfW(buf, L"Не вдалося створити головне вікно (GetLastError = %lu).", GetLastError());
        MessageBoxW(nullptr, buf, L"Lab5 — Помилка", MB_ICONERROR | MB_OK);
        return FALSE;
    }

    hMainWnd = hWnd;
    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
    {
        MyEditor* ped = MyEditor::getInstance();
        ped->SetOnShapeAddedCallback(OnShapeAdded);
        table.SetOnSelectCallback(OnTableRowSelected);
        table.SetOnDeleteCallback(OnTableRowDeleted);

        toolbar.OnCreate(hWnd, hInst);
        ped->Start(new PointShape(), hWnd);
        toolbar.PressButton(ID_TOOL_POINT);
        break;
    }

    case WM_SIZE:
        toolbar.OnSize(hWnd);
        break;

    case WM_NOTIFY:
        toolbar.OnNotify(hWnd, wParam, lParam);
        break;

    case WM_LBUTTONDOWN:
        MyEditor::getInstance()->OnLBdown(hWnd);
        break;

    case WM_LBUTTONUP:
        MyEditor::getInstance()->OnLBup(hWnd);
        break;

    case WM_MOUSEMOVE:
        MyEditor::getInstance()->OnMouseMove(hWnd);
        break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        MyEditor::getInstance()->OnPaint(hWnd, hdc);
        EndPaint(hWnd, &ps);
        break;
    }

    case WM_COMMAND:
    {
        MyEditor* ped = MyEditor::getInstance();
        int wmId = LOWORD(wParam);
        switch (wmId)
        {
        case IDM_POINT:   case ID_TOOL_POINT:   ped->Start(new PointShape(), hWnd);   toolbar.PressButton(ID_TOOL_POINT);   break;
        case IDM_LINE:    case ID_TOOL_LINE:    ped->Start(new LineShape(), hWnd);    toolbar.PressButton(ID_TOOL_LINE);    break;
        case IDM_RECT:    case ID_TOOL_RECT:    ped->Start(new RectShape(), hWnd);    toolbar.PressButton(ID_TOOL_RECT);    break;
        case IDM_ELLIPSE: case ID_TOOL_ELLIPSE: ped->Start(new EllipseShape(), hWnd); toolbar.PressButton(ID_TOOL_ELLIPSE); break;
        case IDM_LINEOO:  case ID_TOOL_LINEOO:  ped->Start(new LineOOShape(), hWnd);  toolbar.PressButton(ID_TOOL_LINEOO);  break;
        case IDM_CUBE:    case ID_TOOL_CUBE:    ped->Start(new CubeShape(), hWnd);    toolbar.PressButton(ID_TOOL_CUBE);    break;

        case IDM_TABLE:
            table.Toggle(hWnd, hInst);
            break;

        case IDM_LOAD_FILE:
            LoadShapesFromFile(hWnd);
            break;

        case IDM_CLEAR_ALL:
            ped->ClearAll(hWnd);
            table.Clear();
            RewriteAllShapesToFile();
            break;

        case IDM_ABOUT:
            DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
            break;

        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;

        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
    break;

    case WM_DESTROY:
        table.Close();
        MyEditor::destroyInstance();
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
