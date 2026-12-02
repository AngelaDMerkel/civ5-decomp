// c5d-cflags: -/GL -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct Point2_00543590
{
    Point2_00543590(const Point2_00543590& o) : x(o.x), y(o.y) {}

    bool operator<(const Point2_00543590& o) const
    {
        if (y < o.y)
            return true;
        if (y > o.y)
            return false;
        return x < o.x;
    }

    float x;
    float y;
};

// std::_Insertion_sort over Point2_00543590, emitted on its own.
template void std::_Insertion_sort<Point2_00543590*>(Point2_00543590*, Point2_00543590*);
