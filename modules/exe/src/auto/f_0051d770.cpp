// c5d-cflags: -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct DepthItem_0051d770
{
    DepthItem_0051d770(const DepthItem_0051d770& o)
        : m_kind(o.m_kind), m_a(o.m_a), m_b(o.m_b), m_c(o.m_c), m_depth(o.m_depth), m_x(o.m_x), m_y(o.m_y)
    {
    }

    bool operator<(const DepthItem_0051d770& o) const { return m_depth < o.m_depth; }

    unsigned char m_kind;
    int m_a;
    int m_b;
    int m_c;
    // src: GUESS (confidence: low)
    float m_depth;   // +0x10
    float m_x;
    float m_y;
};

// std::_Insertion_sort over DepthItem_0051d770, emitted on its own.
template void std::_Insertion_sort<DepthItem_0051d770*>(DepthItem_0051d770*, DepthItem_0051d770*);
