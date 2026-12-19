#pragma once

#include <windows.h>
#include <cstring>

// ============================================================================
// Спільний протокол обміну повідомленнями для програмної системи ЛР №6
// Варіант 0 (Ж = 24, 24 mod 4 = 0)
// Компоненти: Lab6 (Менеджер), Object2 (Генератор), Object3 (Графік y=f(x))
// ============================================================================

// Імена класів головних вікон для пошуку через FindWindowW
static constexpr wchar_t LAB6_CLASS_NAME[] = L"LAB6_MANAGER";
static constexpr wchar_t OBJ2_CLASS_NAME[] = L"OBJECT2";
static constexpr wchar_t OBJ3_CLASS_NAME[] = L"OBJECT3";

// Ідентифікатори командних повідомлень (wParam у WM_COMMAND, > 10000 щоб не перетинатися з меню)
static constexpr WPARAM MSG_OBJ2_READY = 10001; // Object2 створений, lParam = HWND Object2
static constexpr WPARAM MSG_OBJ2_DONE  = 10002; // Object2 записав дані в Clipboard, lParam = HWND Object2
static constexpr WPARAM MSG_OBJ3_READY = 10003; // Object3 створений, lParam = HWND Object3
static constexpr WPARAM MSG_OBJ3_DONE  = 10004; // Object3 побудував графік, lParam = HWND Object3

// Ідентифікатори пакетів даних (dwData у COPYDATASTRUCT)
static constexpr ULONG_PTR COPYDATA_PARAMS = 1; // 5 параметрів: nPoint, xMin, xMax, yMin, yMax
static constexpr ULONG_PTR COPYDATA_PLOT   = 2; // Команда на побудову графіка + 5 параметрів діапазону

// Структура параметрів варіанту 0 (суцільний масив із 5 значень типу long)
struct Lab6Params
{
    long nPoint;
    long xMin;
    long xMax;
    long yMin;
    long yMax;
};

// Допоміжна функція надсилання масиву байтів через WM_COPYDATA (метод. посібник, с. 96)
inline LRESULT SendCopyData(HWND hWndDest, HWND hWndSrc, const void* lp, DWORD cb, ULONG_PTR dwTag)
{
    COPYDATASTRUCT cds;
    cds.dwData = dwTag;
    cds.cbData = cb;
    cds.lpData = const_cast<void*>(lp);
    return SendMessageW(hWndDest, WM_COPYDATA, reinterpret_cast<WPARAM>(hWndSrc), reinterpret_cast<LPARAM>(&cds));
}

// Запис ANSI-тексту у Clipboard Windows (метод. посібник, с. 98)
inline int PutTextToClipboard(HWND hWnd, const char* src)
{
    if (src == nullptr || src[0] == '\0')
        return 0;

    size_t len = std::strlen(src);
    HGLOBAL hglbCopy = GlobalAlloc(GHND, len + 1);
    if (hglbCopy == nullptr)
        return 0;

    char* pTmp = static_cast<char*>(GlobalLock(hglbCopy));
    if (pTmp == nullptr)
    {
        GlobalFree(hglbCopy);
        return 0;
    }
    std::memcpy(pTmp, src, len + 1);
    GlobalUnlock(hglbCopy);

    if (!OpenClipboard(hWnd))
    {
        GlobalFree(hglbCopy);
        return 0;
    }
    EmptyClipboard();
    if (SetClipboardData(CF_TEXT, hglbCopy) == nullptr)
    {
        CloseClipboard();
        GlobalFree(hglbCopy);
        return 0;
    }
    CloseClipboard();
    return 1;
}

// Безпечне зчитування ANSI-тексту з Clipboard Windows (метод. посібник, с. 99, з безпечним копіюванням)
inline long GetTextFromClipboard(HWND hWnd, char* dest, long maxsize)
{
    if (dest == nullptr || maxsize <= 1)
        return 0;
    dest[0] = '\0';

    if (!IsClipboardFormatAvailable(CF_TEXT))
        return 0;
    if (!OpenClipboard(hWnd))
        return 0;

    long res = 0;
    HGLOBAL hglb = GetClipboardData(CF_TEXT);
    if (hglb != nullptr)
    {
        const char* lptstr = static_cast<const char*>(GlobalLock(hglb));
        if (lptstr != nullptr)
        {
            size_t len = std::strlen(lptstr);
            size_t toCopy = (len < static_cast<size_t>(maxsize - 1)) ? len : static_cast<size_t>(maxsize - 1);
            std::memcpy(dest, lptstr, toCopy);
            dest[toCopy] = '\0';
            res = static_cast<long>(toCopy);
            GlobalUnlock(hglb);
        }
    }
    CloseClipboard();
    return res;
}
