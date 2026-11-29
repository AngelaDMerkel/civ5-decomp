// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"

typedef stdext::_Hash<stdext::_Hmap_traits<std::string, int,
    StringHashCompare_10002420,
    std::allocator<std::pair<const std::string, int> >, false> > Hash_10005a70;

// src: LIB 0x10005a70
template Hash_10005a70::_Hash(const Hash_10005a70::key_compare&, const Hash_10005a70::allocator_type&);
