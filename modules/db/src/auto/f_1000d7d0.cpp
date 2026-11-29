// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"
namespace Database { class Results; }
typedef stdext::_Hash<stdext::_Hmap_traits<std::string, Database::Results*,
    StringHashCompare_10002420,
    std::allocator<std::pair<const std::string, Database::Results*> >, false> > Hash_1000d7d0;

// src: LIB 0x1000d7d0
template Hash_1000d7d0::_Pairib Hash_1000d7d0::_Insert(const Hash_1000d7d0::value_type&, Hash_1000d7d0::iterator);
