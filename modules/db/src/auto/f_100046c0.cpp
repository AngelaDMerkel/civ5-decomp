// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"

typedef stdext::_Hash<stdext::_Hmap_traits<std::string, unsigned int,
    StringHashCompare_10002420,
    std::allocator<std::pair<const std::string, unsigned int> >, false> > Hash_100046c0;

// src: LIB 0x100046c0
template Hash_100046c0::iterator Hash_100046c0::lower_bound(const std::string&);
