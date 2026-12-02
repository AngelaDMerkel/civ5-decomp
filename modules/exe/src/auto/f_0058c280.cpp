// c5d-cflags: -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct SortEntry_0058c280
{
    unsigned int m_primary;
    unsigned int m_secondary;
    int m_data;

    bool operator<(const SortEntry_0058c280& o) const { return m_primary > o.m_primary ? true : (m_secondary > o.m_secondary); }
};

// std::_Insertion_sort over SortEntry_0058c280, emitted on its own.
template void std::_Insertion_sort<SortEntry_0058c280*>(SortEntry_0058c280*, SortEntry_0058c280*);
