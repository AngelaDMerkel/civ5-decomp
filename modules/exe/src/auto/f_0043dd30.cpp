// c5d-cflags: -/arch:SSE2
// src: GUESS (confidence: low)
class Countdown_0043dd30
{
public:
    // src: GUESS (confidence: low) [0x0043dd30]
    bool IsExpired() const;

    char m_pad00[0xc];
    float m_fStart;
    float m_fNow;
    int m_pad14;
    float m_fLength;
    int m_pad1c;
    unsigned int m_uSteps;
    char m_pad24[0x10];
    bool m_bStepped;
};

bool Countdown_0043dd30::IsExpired() const
{
    bool bExpired;
    if (m_bStepped)
        bExpired = (unsigned int)(m_fNow / m_fLength) > m_uSteps;
    else
        bExpired = m_fNow - m_fStart >= m_fLength;
    return bExpired;
}
