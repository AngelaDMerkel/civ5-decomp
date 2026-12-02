// src: GUESS (confidence: low) [0x00a1bc68]
extern float g_minPositive_00a0b4ec;

// src: GUESS (confidence: low)
inline float QuadraticFalloff_00617c10(float t, float strength)
{
    return 1.0f - t * t * strength;
}

// src: GUESS (confidence: low)
class ZoomFade_00617c10
{
public:
    float GetFade(float distance, float height);

private:
    char m_pad0[0x34b0];
    // src: GUESS (confidence: low)
    float m_nearRange;   // +0x34b0
    // src: GUESS (confidence: low)
    float m_farRange;    // +0x34b4
};

// src: GUESS (confidence: low)
float ZoomFade_00617c10::GetFade(float distance, float height)
{
    float farStart = height - m_farRange;
    if (distance > g_minPositive_00a0b4ec && m_nearRange > distance)
        return QuadraticFalloff_00617c10((m_nearRange - distance) / m_nearRange, 0.4f);
    if (distance > farStart)
    {
        float t = (distance - farStart) / m_farRange;
        return QuadraticFalloff_00617c10(1.0f > t ? t : 1.0f, 0.7f);
    }
    return 1.0f;
}
