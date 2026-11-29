// c5d-cflags: -/EHsc
#include <hash_map>
#include <string>

// src: LIB 0x10005490
template stdext::_Hash<stdext::_Hmap_traits<std::string, unsigned int,
    stdext::hash_compare<std::string, std::less<std::string> >,
    std::allocator<std::pair<const std::string, unsigned int> >, true> >::~_Hash();
