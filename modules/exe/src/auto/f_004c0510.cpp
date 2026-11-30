#include <string.h>

// src: GUESS (confidence: low)
struct FlagBlock_004c0510 {
    int m_values[16];

    inline void Reset()
    {
        memset(this, 0, sizeof(*this));
        m_values[10] = 1;
        m_values[5] = 1;
        m_values[0] = 1;
    }
};

// src: GUESS (confidence: low)
struct Quad_004c0510 {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;

    inline void Clear()
    {
        m_00 = 0;
        m_04 = 0;
        m_08 = 0;
        m_0c = 0;
    }
};

// src: GUESS (confidence: low)
struct FlagState_004c0510 {
    FlagBlock_004c0510 m_first;
    FlagBlock_004c0510 m_second;
    Quad_004c0510 m_quad;
    int m_90;
    int m_94;
    int m_98;

    FlagState_004c0510();
};

// src: GUESS (confidence: low) [0x004c0510]
FlagState_004c0510::FlagState_004c0510()
{
    m_first.Reset();
    m_second.Reset();
    m_quad.Clear();
    m_98 = 0;
    m_94 = 0;
}
