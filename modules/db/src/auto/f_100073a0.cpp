// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>

// src: GUESS (confidence: low)
struct StringHashCompare_10007460 : public stdext::hash_compare<std::string, std::less<std::string> > {
};

// src: LIB 0x100073a0
template stdext::_Hash<stdext::_Hmap_traits<std::string, unsigned int,
    StringHashCompare_10007460,
    std::allocator<std::pair<const std::string, unsigned int> >, false> >::iterator
stdext::_Hash<stdext::_Hmap_traits<std::string, unsigned int,
    StringHashCompare_10007460,
    std::allocator<std::pair<const std::string, unsigned int> >, false> >::lower_bound(const std::string&);
