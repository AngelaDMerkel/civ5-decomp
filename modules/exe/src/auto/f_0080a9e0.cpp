// c5d-cflags: -/O2 -/Ob1 +/Od

// src: GUESS (confidence: low)
struct StackUser_0080a9e0 {
    unsigned char m_pad0[0x12c];
    // src: GUESS (confidence: low)
    int m_iValue;    // +0x12c
};

// src: GUESS (confidence: low)
extern int g_iStackCount_0080a9e0;
// src: GUESS (confidence: low)
extern int g_aiStack_0080a9e0[];

// src: GUESS (confidence: low) [0x0080a9e0]
int PopValue_0080a9e0(StackUser_0080a9e0* pUser)
{
    if (g_iStackCount_0080a9e0 == 0)
        return -1;
    --g_iStackCount_0080a9e0;
    pUser->m_iValue = g_aiStack_0080a9e0[g_iStackCount_0080a9e0];
    return 0;
}
