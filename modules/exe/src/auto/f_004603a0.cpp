// src: GUESS (confidence: low)
struct RandomGenerator_004603a0 {
    // src: GUESS (confidence: low)
    unsigned int m_uiSeed;      // +0x00
    // src: GUESS (confidence: low)
    unsigned int m_uiCalls;     // +0x04
    int m_i08;
    // src: GUESS (confidence: low)
    unsigned int m_uiModulus;   // +0x0c
    // src: GUESS (confidence: low)
    double m_dScale;            // +0x10

    unsigned int NextScaled(unsigned int uiMax);
};

// src: GUESS (confidence: low) [0x004603a0]
unsigned int RandomGenerator_004603a0::NextScaled(unsigned int uiMax)
{
    ++m_uiCalls;
    m_uiSeed = m_uiSeed * 214013 + 2531011;
    if (m_uiModulus > 0)
        m_uiSeed %= m_uiModulus;
    double dValue = (double)m_uiSeed * m_dScale;
    return (unsigned int)(dValue * (float)uiMax);
}
