// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"
namespace Database { class Results; }
// src: LIB 0x1000d990
template void stdext::_Hash<stdext::_Hmap_traits<std::string, Database::Results*,
    StringHashCompare_10002420,
    std::allocator<std::pair<const std::string, Database::Results*> >, false> >::_Reinsert();
