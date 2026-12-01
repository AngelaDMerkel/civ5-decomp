#include <windows.h>

// src: GUESS (confidence: low)
class UnkWindow_00493a20
{
public:
    // Confines the cursor to the window's client area, or frees it.
    // src: GUESS (confidence: medium) [0x00493a20]
    void SetCursorClipped(bool clipped);

    char m_pad0[0xa4];
    // src: GUESS (confidence: low)
    HWND m_hWnd;
    char m_padA8[0x938 - 0xa8];
    // src: GUESS (confidence: low)
    unsigned int m_flags;

    bool IsCursorClipped() const { return ((m_flags >> 3) & 1) != 0; }
};

void UnkWindow_00493a20::SetCursorClipped(bool clipped)
{
    if (IsCursorClipped() == clipped)
        return;
    if (clipped)
        m_flags |= 8;
    else
        m_flags &= ~8u;
    if (IsCursorClipped())
    {
        WINDOWINFO info;
        GetWindowInfo(m_hWnd, &info);
        ClipCursor(&info.rcClient);
    }
    else
    {
        ClipCursor(NULL);
    }
}
