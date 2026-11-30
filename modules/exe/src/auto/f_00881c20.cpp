#include <vector>

// src: GUESS (confidence: low)
struct Widget_00881c20 {
    unsigned char m_pad0[0x18];
    // src: GUESS (confidence: low)
    unsigned int m_uiFlags;   // +0x18
    unsigned char m_pad1c[0x28 - 0x1c];
    // src: GUESS (confidence: low)
    bool m_bHidden;           // +0x28
    unsigned char m_pad29[0x44 - 0x29];
    // src: GUESS (confidence: low)
    int m_iId;                // +0x44
};

// src: GUESS (confidence: low)
struct WidgetList_00881c20 {
    int m_i00;
    // src: GUESS (confidence: low)
    Widget_00881c20** m_ppBegin;  // +0x4
    // src: GUESS (confidence: low)
    Widget_00881c20** m_ppEnd;    // +0x8

    // src: GUESS (confidence: low)
    Widget_00881c20* Find(int iId) const
    {
        for (Widget_00881c20** pp = m_ppBegin; pp != m_ppEnd; ++pp)
        {
            if ((*pp)->m_iId == iId)
                return *pp;
        }
        return 0;
    }

    Widget_00881c20* FindVisible(int iId) const;
};

// src: GUESS (confidence: low) [0x00881c20]
Widget_00881c20* WidgetList_00881c20::FindVisible(int iId) const
{
    for (Widget_00881c20** pp = m_ppBegin; pp != m_ppEnd; ++pp)
    {
        if ((*pp)->m_iId == iId)
        {
            Widget_00881c20* pWidget = *pp;
            if ((pWidget->m_uiFlags & 1) && !pWidget->m_bHidden)
                return pWidget;
            return 0;
        }
    }
    return 0;
}
