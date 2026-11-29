// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>

// src: GUESS (confidence: low)
struct StringHashCompare_10007460 : public stdext::hash_compare<std::string, std::less<std::string> > {
};

// src: LIB 0x10007590
template void stdext::_Hash<stdext::_Hmap_traits<std::string, unsigned int,
    StringHashCompare_10007460,
    std::allocator<std::pair<const std::string, unsigned int> >, false> >::_Copy(const stdext::_Hash<stdext::_Hmap_traits<std::string, unsigned int,
    StringHashCompare_10007460,
    std::allocator<std::pair<const std::string, unsigned int> >, false> >&);
