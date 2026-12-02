// c5d-cflags: -/GL
// c5d-pch: limits
#include <limits>

// src: GUESS (confidence: low)
inline bool IsFiniteFloat_0055bb20(float v)
{
    float inf = std::numeric_limits<float>::infinity();
    return v == v && v != inf && v != -inf;
}

// src: GUESS (confidence: low)
class LinearRange_0055bb20
{
public:
    float Evaluate(float t);

private:
    char m_pad0[0xec];
    // src: GUESS (confidence: low)
    float m_scale;
    char m_padf0[4];
    // src: GUESS (confidence: low)
    float m_min;
    // src: GUESS (confidence: low)
    float m_max;
    // src: GUESS (confidence: low)
    float m_offset;
};

// src: GUESS (confidence: low)
float LinearRange_0055bb20::Evaluate(float t)
{
    float v = m_scale * t + m_offset;
    if (v < m_min)
        return m_min;
    if (v > m_max)
        return m_max;
    if (IsFiniteFloat_0055bb20(v))
        return v;
    return m_min;
}
