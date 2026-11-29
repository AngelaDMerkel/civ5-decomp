// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"

typedef stdext::_Hash<stdext::_Hmap_traits<std::string, int,
    StringHashCompare_10002420,
    std::allocator<std::pair<const std::string, int> >, false> > Hash_100045d0;

// src: LIB 0x100045d0
template Hash_100045d0::iterator Hash_100045d0::lower_bound(const std::string&);
