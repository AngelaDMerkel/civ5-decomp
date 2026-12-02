#include <algorithm>

// src: GUESS (confidence: low)
struct GridPoint_00542540
{
    float x;
    float y;
};

// Orders points by x, then y, treating differences up to 0.01 as equal.
// src: GUESS (confidence: low)
struct GridPointLess_00542540
{
    bool operator()(const GridPoint_00542540* a, const GridPoint_00542540* b) const
    {
        if (b->x - a->x > 0.01f)
            return true;
        if (a->x - b->x > 0.01f)
            return false;
        return b->y - a->y > 0.01f;
    }
};

// std::_Med3 over GridPoint_00542540 pointers, emitted on its own.
template void std::_Med3<GridPoint_00542540**, GridPointLess_00542540>(
    GridPoint_00542540**, GridPoint_00542540**, GridPoint_00542540**, GridPointLess_00542540);
