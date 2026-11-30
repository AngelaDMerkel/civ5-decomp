// c5d-cflags: -/GL
// src: GUESS (confidence: low)
struct GlobalState_0055bbf0 {
    unsigned char m_pad0[0x6ec];
    // src: GUESS (confidence: low)
    unsigned int m_uiFlags;   // +0x6ec
};

// src: GUESS (confidence: low)
extern GlobalState_0055bbf0* g_pState_0055bbf0;
// src: GUESS (confidence: low)
extern float g_fDefaultLeft_0055bbf0;
// src: GUESS (confidence: low)
extern float g_fDefaultTop_0055bbf0;
// src: GUESS (confidence: low)
extern float g_fDefaultRight_0055bbf0;
// src: GUESS (confidence: low)
extern float g_fDefaultBottom_0055bbf0;

// src: GUESS (confidence: low)
struct Selection_0055bbf0 {
    unsigned char m_pad0[8];
    // src: GUESS (confidence: low)
    int m_iId;   // +0x8
};

// src: GUESS (confidence: low)
struct SelectionView_0055bbf0 {
    unsigned char m_pad0[0x104];
    // src: GUESS (confidence: low)
    bool m_bActive;                 // +0x104
    // src: GUESS (confidence: low)
    unsigned char m_bDirty : 1;     // +0x105
    unsigned char m_pad106[0x110 - 0x106];
    // src: GUESS (confidence: low)
    float m_fLeft;                  // +0x110
    // src: GUESS (confidence: low)
    float m_fTop;                   // +0x114
    // src: GUESS (confidence: low)
    float m_fRight;                 // +0x118
    // src: GUESS (confidence: low)
    float m_fBottom;                // +0x11c

    void Reset(const Selection_0055bbf0* pSelection);
};

// src: GUESS (confidence: low) [0x0055bbf0]
void SelectionView_0055bbf0::Reset(const Selection_0055bbf0* pSelection)
{
    m_bDirty = false;
    m_bActive = false;
    g_pState_0055bbf0->m_uiFlags &= ~0x4cu;
    if (pSelection->m_iId != -1)
    {
        m_fLeft = g_fDefaultLeft_0055bbf0;
        m_fTop = g_fDefaultTop_0055bbf0;
        m_fRight = g_fDefaultRight_0055bbf0;
        m_fBottom = g_fDefaultBottom_0055bbf0;
    }
}
