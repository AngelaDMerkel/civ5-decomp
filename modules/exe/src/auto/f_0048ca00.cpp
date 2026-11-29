// c5d-cflags: -/arch:SSE2
// A linear congruential generator (the MSVC rand() constants).
// src: GUESS (confidence: low)
class Random_0048ca00 {
public:
    // A random float in [fMin, fMax).
    // src: GUESS 0x0048ca00 (confidence: medium)
    float Range(float fMin, float fMax);

private:
    // src: GUESS (confidence: medium)
    unsigned int m_uiSeed;      // +0x00
    // src: GUESS (confidence: medium)
    int m_iCalls;               // +0x04
    int m_pad08;
    // src: GUESS (confidence: medium)
    unsigned int m_uiModulus;   // +0x0c
    // src: GUESS (confidence: medium)
    double m_dScale;            // +0x10
};

float Random_0048ca00::Range(float fMin, float fMax)
{
    ++m_iCalls;
    m_uiSeed = m_uiSeed * 214013 + 2531011;
    if (m_uiModulus > 0) {
        m_uiSeed %= m_uiModulus;
    }
    float fFraction = (float)((double)m_uiSeed * m_dScale);
    return fFraction * (fMax - fMin) + fMin;
}
