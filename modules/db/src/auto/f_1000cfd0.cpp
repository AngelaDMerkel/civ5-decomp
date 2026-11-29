// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"
namespace Database { class Results; }

typedef stdext::_Hash<stdext::_Hmap_traits<std::string, Database::Results*,
    StringHashCompare_10002420,
    std::allocator<std::pair<const std::string, Database::Results*> >, false> > Hash_1000cfd0;

// src: LIB 0x1000cfd0
template Hash_1000cfd0::iterator Hash_1000cfd0::erase(Hash_1000cfd0::const_iterator);
