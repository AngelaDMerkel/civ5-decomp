// c5d-cflags: -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct SortEntry_00572960
{
    int m_00;
    int m_04;
    int m_08;
    unsigned int m_key; // +0x0c
    int m_10;
    int m_14;
    int m_18;

    bool operator<(const SortEntry_00572960& o) const { return m_key < o.m_key; }
};

// std::_Insertion_sort over SortEntry_00572960, emitted on its own.
template void std::_Insertion_sort<SortEntry_00572960*>(SortEntry_00572960*, SortEntry_00572960*);
