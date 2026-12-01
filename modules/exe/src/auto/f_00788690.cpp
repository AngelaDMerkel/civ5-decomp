#include <map>

// src: GUESS (confidence: low)
struct MapValue_00788690
{
    int m_data[20];
};

// std::map<int, MapValue_00788690>::find, emitted on its own.
template std::_Tree<std::_Tmap_traits<int, MapValue_00788690, std::less<int>,
    std::allocator<std::pair<const int, MapValue_00788690> >, false> >::iterator
std::_Tree<std::_Tmap_traits<int, MapValue_00788690, std::less<int>,
    std::allocator<std::pair<const int, MapValue_00788690> >, false> >::find(const int&);
