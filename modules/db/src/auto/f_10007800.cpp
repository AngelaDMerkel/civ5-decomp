// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>

// src: GUESS (confidence: low)
struct StringHashCompare_10007460 : public stdext::hash_compare<std::string, std::less<std::string> > {
};

typedef stdext::_Hash<stdext::_Hmap_traits<std::string, unsigned int,
    StringHashCompare_10007460,
    std::allocator<std::pair<const std::string, unsigned int> >, false> > ColumnHash_10007800;

// src: LIB 0x10007800
template ColumnHash_10007800::_Pairib ColumnHash_10007800::_Insert(
    const ColumnHash_10007800::value_type&, ColumnHash_10007800::iterator);
