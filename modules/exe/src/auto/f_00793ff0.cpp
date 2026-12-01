#include <map>

// src: GUESS (confidence: low)
struct MapValue_00793ff0
{
    int m_data[3];
};

// std::map<int, MapValue_00793ff0>::find, emitted on its own.
template std::_Tree<std::_Tmap_traits<int, MapValue_00793ff0, std::less<int>,
    std::allocator<std::pair<const int, MapValue_00793ff0> >, false> >::iterator
std::_Tree<std::_Tmap_traits<int, MapValue_00793ff0, std::less<int>,
    std::allocator<std::pair<const int, MapValue_00793ff0> >, false> >::find(const int&);
