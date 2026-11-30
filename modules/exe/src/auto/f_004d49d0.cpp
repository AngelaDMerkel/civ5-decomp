// c5d-cflags: -/GL +/GS-
// WM_PAINT handling for a window: hands the paint DC to the attached painter, if any.

#include <windows.h>

// src: GUESS (confidence: low)
struct IPainter_004d49d0
{
    virtual void __stdcall v00() = 0;
    virtual void __stdcall v01() = 0;
    virtual void __stdcall v02() = 0;
    virtual void __stdcall v03() = 0;
    virtual void __stdcall v04() = 0;
    virtual void __stdcall v05() = 0;
    virtual void __stdcall v06() = 0;
    virtual void __stdcall v07() = 0;
    virtual void __stdcall v08() = 0;
    virtual void __stdcall v09() = 0;
    virtual void __stdcall v0a() = 0;
    // src: GUESS (confidence: low)
    virtual void __stdcall Paint(HWND hwnd, HDC hdc) = 0;
};

// src: GUESS (confidence: low)
class Window_004d49d0
{
public:
    // src: GUESS (confidence: low) [0x004d49d0]
    void OnPaint(HWND hwnd);

    char m_pad00[0x28];
    // src: GUESS (confidence: low)
    IPainter_004d49d0* m_painter;  // +0x28
};

void Window_004d49d0::OnPaint(HWND hwnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    if (m_painter != 0)
        m_painter->Paint(hwnd, hdc);
    EndPaint(hwnd, &ps);
}
