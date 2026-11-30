// c5d-cflags: -/arch:SSE2
// Copies up to nine coefficients out of an object, padding the rest of the request with
// zeros; returns how many values were written.

// src: GUESS (confidence: low)
struct Owner_00889300
{
    char m_pad000[0x104];
    // src: GUESS (confidence: low)
    float* m_coefficients;   // +0x104
};

// src: GUESS (confidence: low) [0x00889300]
int GetCoefficients_00889300(const Owner_00889300* owner, float* out, int count)
{
    int i = 0;
    if (owner != 0)
    {
        for (; i < 9; ++i)
        {
            if (i >= count)
                break;
            *out++ = owner->m_coefficients[i];
        }
        for (; i < count; ++i)
            *out++ = 0.0f;
    }
    return i;
}
