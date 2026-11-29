// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"
namespace Database { class Results; }

// src: LIB 0x1000daa0
typedef stdext::_Hash<stdext::_Hmap_traits<std::string, Database::Results*, StringHashCompare_10002420,
    std::allocator<std::pair<const std::string, Database::Results*> >, false> > Hash_1000daa0;
template Hash_1000daa0::iterator Hash_1000daa0::erase(Hash_1000daa0::const_iterator, Hash_1000daa0::const_iterator);
