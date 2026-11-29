// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"
namespace Database { class Results; }

typedef stdext::_Hash<stdext::_Hmap_traits<std::string, Database::Results*, StringHashCompare_10002420,
    std::allocator<std::pair<const std::string, Database::Results*> >, false> > Hash_1000dc70;

// src: LIB 0x1000dc70
template Hash_1000dc70::size_type Hash_1000dc70::erase(const std::string&);
