// src: GUESS (confidence: low)
struct RangeDecoder_0083b610
{
    unsigned int m_uiLow;              // +0x00
    unsigned int m_uiRange;            // +0x04
    const unsigned char** m_ppBase;    // +0x08
    unsigned int m_uiCode;             // +0x0c
    const unsigned char* m_pCur;       // +0x10

    // src: GUESS (confidence: low) [0x0083b610]
    int Init();
};

int RangeDecoder_0083b610::Init()
{
    int iOffset = (int)(m_pCur - *m_ppBase);
    for (int i = 0; i < 4; ++i)
    {
        m_uiCode = (m_uiCode << 8) | *m_pCur;
        ++m_pCur;
    }
    m_uiLow = 0;
    m_uiRange = 0xFFFFFFFF;
    return iOffset;
}
