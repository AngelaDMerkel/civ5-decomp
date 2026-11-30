// src: GUESS (confidence: low)
struct RandomGenerator_00635cf0 {
    // src: GUESS (confidence: low)
    unsigned int m_uiSeed;      // +0x0
    // src: GUESS (confidence: low)
    unsigned int m_uiCalls;     // +0x4
    int m_i08;
    // src: GUESS (confidence: low)
    unsigned int m_uiModulus;   // +0xc

    unsigned int Next(unsigned int uiMax);
};

// src: GUESS (confidence: low) [0x00635cf0]
unsigned int RandomGenerator_00635cf0::Next(unsigned int uiMax)
{
    if (uiMax < 2)
        return 0;
    unsigned int uiMask = uiMax - 1;
    uiMask |= uiMask >> 1;
    uiMask |= uiMask >> 2;
    uiMask |= uiMask >> 4;
    uiMask |= uiMask >> 8;
    uiMask |= uiMask >> 16;
    unsigned int uiResult;
    do
    {
        ++m_uiCalls;
        m_uiSeed = m_uiSeed * 214013 + 2531011;
        if (m_uiModulus > 0)
            m_uiSeed %= m_uiModulus;
        uiResult = m_uiSeed & uiMask;
    } while (uiResult >= uiMax);
    return uiResult;
}
