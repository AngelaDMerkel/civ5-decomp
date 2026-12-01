#include <algorithm>

// src: GUESS (confidence: low)
struct SortKey_00586840
{
    unsigned int m_value;

    bool operator<(const SortKey_00586840& other) const { return m_value < other.m_value; }
};

// The std::sort helper for these keys, emitted on its own.
template void std::_Insertion_sort<SortKey_00586840*>(SortKey_00586840*, SortKey_00586840*);
