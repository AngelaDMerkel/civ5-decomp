#include <map>

// src: GUESS (confidence: low)
struct MapValue_005cdb20
{
    int m_data[1];
};

// std::map<int, MapValue_005cdb20>::find, emitted on its own.
template std::_Tree<std::_Tmap_traits<int, MapValue_005cdb20, std::less<int>,
    std::allocator<std::pair<const int, MapValue_005cdb20> >, false> >::iterator
std::_Tree<std::_Tmap_traits<int, MapValue_005cdb20, std::less<int>,
    std::allocator<std::pair<const int, MapValue_005cdb20> >, false> >::find(const int&);
