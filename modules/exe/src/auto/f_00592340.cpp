// c5d-cflags: -/GL -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct SortKey_00592340
{
    unsigned int m_major;
    unsigned int m_minor;
    int m_value0;
    int m_value1;

    bool operator<(const SortKey_00592340& o) const
    {
        bool less = m_major != o.m_major ? m_major < o.m_major : m_minor < o.m_minor;
        return less;
    }
};

// std::_Insertion_sort1 over SortKey_00592340, emitted on its own.
template void std::_Insertion_sort<SortKey_00592340*>(SortKey_00592340*, SortKey_00592340*);
