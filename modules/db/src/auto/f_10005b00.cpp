// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"

typedef stdext::_Hash<stdext::_Hmap_traits<std::string, unsigned int,
    StringHashCompare_10002420,
    std::allocator<std::pair<const std::string, unsigned int> >, false> > Hash_10005b00;

// src: LIB 0x10005b00
template Hash_10005b00::_Hash(const Hash_10005b00::key_compare&, const Hash_10005b00::allocator_type&);
