// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"
namespace Database { class Results; }

typedef stdext::_Hash<stdext::_Hmap_traits<std::string, Database::Results*,
    StringHashCompare_10002420,
    std::allocator<std::pair<const std::string, Database::Results*> >, false> > Hash_1000ce30;

// src: LIB 0x1000ce30
template Hash_1000ce30::iterator Hash_1000ce30::lower_bound(const std::string&);
