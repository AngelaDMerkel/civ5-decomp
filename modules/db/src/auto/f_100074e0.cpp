// c5d-cflags: -/EHsc
#include <hash_map>
#include <string>

// src: GUESS (confidence: low)
struct StringHashCompare_100074e0 : public stdext::hash_compare<std::string, std::less<std::string> > {
};

// src: LIB 0x100074e0
template stdext::_Hash<stdext::_Hmap_traits<std::string, unsigned int,
    StringHashCompare_100074e0,
    std::allocator<std::pair<const std::string, unsigned int> >, true> >::~_Hash();
