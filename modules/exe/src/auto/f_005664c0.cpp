#include <map>

// src: GUESS (confidence: low)
struct MapValue_005664c0
{
    int m_data[3];
};

// std::map<unsigned int, MapValue_005664c0>::find, emitted on its own.
template std::_Tree<std::_Tmap_traits<unsigned int, MapValue_005664c0, std::less<unsigned int>,
    std::allocator<std::pair<const unsigned int, MapValue_005664c0> >, false> >::iterator
std::_Tree<std::_Tmap_traits<unsigned int, MapValue_005664c0, std::less<unsigned int>,
    std::allocator<std::pair<const unsigned int, MapValue_005664c0> >, false> >::find(const unsigned int&);
