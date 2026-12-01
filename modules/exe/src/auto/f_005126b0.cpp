// c5d-cflags: -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct SortItem_005126b0
{
    int m_a;
    int m_b;
    float m_key;

    bool operator<(const SortItem_005126b0& o) const { return m_key < o.m_key; }
};

// std::_Med3 over SortItem_005126b0, emitted on its own.
template void std::_Med3<SortItem_005126b0*>(SortItem_005126b0*, SortItem_005126b0*, SortItem_005126b0*);
