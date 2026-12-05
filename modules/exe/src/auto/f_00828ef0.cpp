#include <algorithm>

// src: GUESS (confidence: low)
struct SortEntry_00828ef0
{
    unsigned short m_key; // +0x00
    unsigned short m_pad02;
    int m_a;              // +0x04
    int m_b;              // +0x08

    bool operator<(const SortEntry_00828ef0& o) const { return m_key < o.m_key; }
};

// std::_Insertion_sort over SortEntry_00828ef0, emitted on its own.
template void std::_Insertion_sort<SortEntry_00828ef0*>(SortEntry_00828ef0*, SortEntry_00828ef0*);
