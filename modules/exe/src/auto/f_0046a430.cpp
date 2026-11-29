#include <windows.h>

// The application's main window and its message loop state (vtable 0x0093e4cc).
// src: GUESS (confidence: low)
class Vtbl_0093e4cc {
public:
    // Closes the main window once and ends the message loop with iExitCode.
    // src: GUESS 0x0046a430 (confidence: medium)
    void Quit(int iExitCode);

private:
    char m_pad00[0x90];
    // src: GUESS (confidence: medium)
    bool m_bQuitting;          // +0x90
    char m_pad91[0x0b];
    // src: GUESS (confidence: medium)
    HACCEL m_hAccelerators;    // +0x9c
    int m_padA0;
    // src: GUESS (confidence: medium)
    HWND m_hWnd;               // +0xa4
};

void Vtbl_0093e4cc::Quit(int iExitCode)
{
    if (!m_bQuitting) {
        m_bQuitting = true;
        DestroyWindow(m_hWnd);
        PostQuitMessage(iExitCode);
        if (m_hAccelerators != 0) {
            DestroyAcceleratorTable(m_hAccelerators);
        }
        m_hAccelerators = 0;
    }
}
