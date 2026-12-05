// c5d-cflags: -/GL -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct Point_00543740
{
    float m_x;
    float m_y;
};

// src: GUESS (confidence: low)
struct PointGreater_00543740
{
    bool operator()(const Point_00543740* a, const Point_00543740* b) const
    {
        if (b->m_x - a->m_x > 0.01f)
            return true;
        if (a->m_x - b->m_x > 0.01f)
            return false;
        return b->m_y - a->m_y > 0.01f;
    }
};

// std::_Insertion_sort1 over Point_00543740 pointers, emitted on its own.
template void std::_Insertion_sort<Point_00543740**, PointGreater_00543740>(Point_00543740**, Point_00543740**,
                                                                            PointGreater_00543740);
