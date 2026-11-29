// src: GUESS (confidence: low)
extern float g_minPositive_00a0b4ec;

// src: GUESS (confidence: low)
class Unk_0055bad0 {
public:
    // How far the current value is between the minimum and maximum (1 when they coincide).
    // src: GUESS 0x0055bad0 (confidence: medium)
    float GetFraction() const;

private:
    char m_pad00[0xf4];
    // src: GUESS (confidence: medium)
    float m_fMin;    // +0xf4
    // src: GUESS (confidence: medium)
    float m_fMax;    // +0xf8
    // src: GUESS (confidence: medium)
    float m_fValue;  // +0xfc
};

float Unk_0055bad0::GetFraction() const
{
    float fMin = m_fMin;
    float fRange = m_fMax - fMin;
    if (fRange == g_minPositive_00a0b4ec) {
        return 1.0f;
    }
    return (m_fValue - fMin) / fRange;
}
