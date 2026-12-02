#include <windows.h>

// Remembers the user's mouse-keys and sticky-keys settings and switches both
// shortcuts off while the game runs.
// src: GUESS (confidence: medium)
class AccessibilityShortcuts_00465d30
{
public:
    void SaveAndDisable();

private:
    // src: GUESS (confidence: medium)
    MOUSEKEYS m_savedMouseKeys;      // +0x00
    // src: GUESS (confidence: medium)
    STICKYKEYS m_savedStickyKeys;    // +0x1c
};

// src: GUESS (confidence: medium)
void AccessibilityShortcuts_00465d30::SaveAndDisable()
{
    ZeroMemory(&m_savedMouseKeys, sizeof(m_savedMouseKeys));
    m_savedMouseKeys.cbSize = sizeof(m_savedMouseKeys);
    if (SystemParametersInfoA(SPI_GETMOUSEKEYS, sizeof(MOUSEKEYS), &m_savedMouseKeys, 0))
    {
        MOUSEKEYS off;
        ZeroMemory(&off, sizeof(off));
        off.cbSize = sizeof(off);
        SystemParametersInfoA(SPI_SETMOUSEKEYS, sizeof(MOUSEKEYS), &off, SPIF_SENDCHANGE);
    }

    ZeroMemory(&m_savedStickyKeys, sizeof(m_savedStickyKeys));
    m_savedStickyKeys.cbSize = sizeof(m_savedStickyKeys);
    if (SystemParametersInfoA(SPI_GETSTICKYKEYS, sizeof(STICKYKEYS), &m_savedStickyKeys, 0))
    {
        STICKYKEYS off;
        ZeroMemory(&off, sizeof(off));
        off.cbSize = sizeof(off);
        SystemParametersInfoA(SPI_SETSTICKYKEYS, sizeof(STICKYKEYS), &off, SPIF_SENDCHANGE);
    }
}
