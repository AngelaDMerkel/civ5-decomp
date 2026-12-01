// c5d-cflags: -/GL
#include <math.h>

// src: EXE [0x00a1bc50]
extern float g_float_009f72f4;

// src: GUESS (confidence: low)
class UnkCurve_0068b500
{
public:
    float Apply(float t) const;

    char m_pad0[0x40];
    // src: GUESS (confidence: low)
    unsigned int m_flags;
    char m_pad44[0x98 - 0x44];
    // src: GUESS (confidence: low)
    float m_exponent;
    int m_pad9c;
    // src: GUESS (confidence: low)
    int m_mode;
};

// src: GUESS (confidence: low) [0x0068b500]
float UnkCurve_0068b500::Apply(float t) const
{
    if (m_flags & 0x400000)
        t = g_float_009f72f4 - t;
    switch (m_mode)
    {
    case 1:
        return (float)pow((double)t, (double)m_exponent);
    case 2:
        return (float)pow((double)t, (double)(1.0f / m_exponent));
    }
    return t;
}
