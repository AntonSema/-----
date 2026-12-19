#pragma once
#include <windows.h>
#include "../Common/ipc_protocol.h"

// Єдина інтерфейсна функція модуля діалогу параметрів
int Func_ParamsDlg(HINSTANCE hInst, HWND hWndParent, Lab6Params& params);
