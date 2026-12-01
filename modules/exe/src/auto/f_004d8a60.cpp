#include <algorithm>

// src: GUESS (confidence: low)
struct HeapEntry40_004d8a60
{
    // src: GUESS (confidence: low)
    unsigned int m_key;
    int m_data[15];

    bool operator<(const HeapEntry40_004d8a60& other) const { return m_key < other.m_key; }
};

// The std::push_heap helper for these entries, emitted on its own.
template void std::_Push_heap<HeapEntry40_004d8a60*, int, HeapEntry40_004d8a60>(
    HeapEntry40_004d8a60*, int, int, HeapEntry40_004d8a60);
