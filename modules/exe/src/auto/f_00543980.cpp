// c5d-cflags: -/GL -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct Point_00543980
{
    float m_x;
    float m_y;

    Point_00543980(const Point_00543980& o) : m_x(o.m_x), m_y(o.m_y) {}

    bool operator<(const Point_00543980& o) const
    {
        if (m_y < o.m_y)
            return true;
        if (o.m_y < m_y)
            return false;
        return m_x < o.m_x;
    }
};

// std::_Med3 over Point_00543980, emitted on its own.
template void std::_Med3<Point_00543980*>(Point_00543980*, Point_00543980*, Point_00543980*);
