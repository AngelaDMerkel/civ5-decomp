#include <algorithm>

// src: GUESS (confidence: low)
struct SortRecord_00833600
{
    unsigned int m_primary;      // +0x00
    int m_04;
    unsigned short m_secondary;  // +0x08
    short m_0a;
    int m_0c;
    unsigned int m_tertiary;     // +0x10
    int m_14;
    int m_18;
    int m_1c;
    int m_20;

    bool operator<(const SortRecord_00833600& o) const
    {
        if (m_primary < o.m_primary)
            return true;
        if (m_primary > o.m_primary)
            return false;
        if (m_secondary < o.m_secondary)
            return true;
        if (m_secondary > o.m_secondary)
            return false;
        if (m_tertiary < o.m_tertiary)
            return true;
        return false;
    }
};

// std::_Push_heap over SortRecord_00833600, emitted on its own.
template void std::_Push_heap<SortRecord_00833600*, int, SortRecord_00833600>(SortRecord_00833600*, int, int, SortRecord_00833600);
