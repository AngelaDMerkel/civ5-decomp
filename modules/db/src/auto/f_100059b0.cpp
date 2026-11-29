// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"

// src: LIB 0x100059b0
template void stdext::_Hash<stdext::_Hmap_traits<std::string, unsigned int,
    StringHashCompare_10002420,
    std::allocator<std::pair<const std::string, unsigned int> >, false> >::_Reinsert();
