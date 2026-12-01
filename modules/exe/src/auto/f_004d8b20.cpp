#include <algorithm>

// src: GUESS (confidence: low)
struct SortBlock_004d8b20
{
    unsigned int m_key;
    int m_data[15];

    bool operator<(const SortBlock_004d8b20& o) const { return m_key < o.m_key; }
};

// std::_Med3 over SortBlock_004d8b20, emitted on its own.
template void std::_Med3<SortBlock_004d8b20*>(SortBlock_004d8b20*, SortBlock_004d8b20*, SortBlock_004d8b20*);
