#include <set>

// src: GUESS (confidence: low)
struct GridCoord_00689500
{
    short x;
    short y;

    bool operator<(const GridCoord_00689500& o) const { return y != o.y ? y < o.y : x < o.x; }
};

typedef std::_Tree<std::_Tset_traits<GridCoord_00689500, std::less<GridCoord_00689500>,
    std::allocator<GridCoord_00689500>, false> > GridCoordTree_00689500;

// src: LIB [0x00689500]
template std::pair<GridCoordTree_00689500::iterator, GridCoordTree_00689500::iterator>
    GridCoordTree_00689500::equal_range(const GridCoord_00689500&);
