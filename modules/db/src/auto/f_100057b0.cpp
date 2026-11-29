// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"

typedef stdext::_Hash<stdext::_Hmap_traits<std::string, unsigned int,
    StringHashCompare_10002420,
    std::allocator<std::pair<const std::string, unsigned int> >, false> > Hash_100057b0;

// src: LIB 0x100057b0
template Hash_100057b0::_Pairib Hash_100057b0::_Insert(const Hash_100057b0::value_type&, Hash_100057b0::iterator);
