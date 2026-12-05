// c5d-cflags: -/GL
#include <algorithm>

// src: GUESS (confidence: low)
struct DepthEntry_00861280
{
    int m_id;
    float m_depth;
    int m_data;
    int m_layer;

    bool operator<(const DepthEntry_00861280& o) const
    {
        if (m_layer < o.m_layer)
            return true;
        if (m_layer > o.m_layer)
            return false;
        return m_depth < o.m_depth;
    }
};

// std::_Insertion_sort1 over DepthEntry_00861280, emitted on its own.
template void std::_Insertion_sort<DepthEntry_00861280*>(DepthEntry_00861280*, DepthEntry_00861280*);
