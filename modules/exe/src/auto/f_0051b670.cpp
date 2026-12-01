// c5d-cflags: -/arch:SSE2 +/arch:SSE
#include <utility>

// src: GUESS (confidence: low)
struct UnkRecord1C_0051b670
{
    UnkRecord1C_0051b670(const UnkRecord1C_0051b670& o)
        : m_00(o.m_00), m_04(o.m_04), m_08(o.m_08), m_0C(o.m_0C), m_10(o.m_10), m_14(o.m_14), m_18(o.m_18)
    {
    }

    char m_00;
    int m_04;
    int m_08;
    int m_0C;
    float m_10;
    float m_14;
    float m_18;
};

// std::swap for these records, emitted on its own.
template void std::swap<UnkRecord1C_0051b670>(UnkRecord1C_0051b670&, UnkRecord1C_0051b670&);
