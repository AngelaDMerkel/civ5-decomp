// c5d-cflags: -/EHsc
#include <hash_map>
#include <string>

// src: LIB 0x10005310
template stdext::_Hash<stdext::_Hmap_traits<std::string, int,
    stdext::hash_compare<std::string, std::less<std::string> >,
    std::allocator<std::pair<const std::string, int> >, false> >::~_Hash();
