// c5d-cflags: -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct SortEntry_00513260
{
    int m_a;
    int m_b;
    float m_key; // +0x08

    bool operator<(const SortEntry_00513260& o) const { return m_key < o.m_key; }
};

// std::_Insertion_sort over SortEntry_00513260, emitted on its own.
template void std::_Insertion_sort<SortEntry_00513260*>(SortEntry_00513260*, SortEntry_00513260*);
