// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"

typedef stdext::_Hash<stdext::_Hmap_traits<std::string, int,
    StringHashCompare_10002420,
    std::allocator<std::pair<const std::string, int> >, false> > Hash_100055f0;

// src: LIB 0x100055f0
template Hash_100055f0::_Pairib Hash_100055f0::_Insert(const Hash_100055f0::value_type&, Hash_100055f0::iterator);
