// c5d-cflags: -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct SortEntry_005e6760
{
    int m_a;
    int m_b;
    unsigned int m_key; // +0x08

    bool operator<(const SortEntry_005e6760& o) const { return m_key < o.m_key; }
};

// std::_Insertion_sort over SortEntry_005e6760, emitted on its own.
template void std::_Insertion_sort<SortEntry_005e6760*>(SortEntry_005e6760*, SortEntry_005e6760*);
