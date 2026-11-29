#include <windows.h>

// Default handling, and anything the default leaves at 0 goes to the parent window.
// src: GUESS 0x00420320 (confidence: medium)
LRESULT CALLBACK ForwardToParentWndProc_00420320(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    LRESULT lResult = DefWindowProcA(hWnd, uMsg, wParam, lParam);
    if (lResult != 0) {
        return lResult;
    }
    HWND hParent = GetParent(hWnd);
    if (hParent != 0) {
        return SendMessageA(hParent, uMsg, wParam, lParam);
    }
    return 0;
}
