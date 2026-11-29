// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"

// src: LIB 0x10005970
template void stdext::_Hash<stdext::_Hmap_traits<std::string, int,
    StringHashCompare_10002420,
    std::allocator<std::pair<const std::string, int> >, false> >::_Reinsert();
