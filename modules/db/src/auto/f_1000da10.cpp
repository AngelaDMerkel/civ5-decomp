// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"
namespace Database { class Results; }

typedef stdext::_Hash<stdext::_Hmap_traits<std::string, Database::Results*,
    StringHashCompare_10002420,
    std::allocator<std::pair<const std::string, Database::Results*> >, false> > Hash_1000da10;

// src: LIB 0x1000da10
template Hash_1000da10::_Hash(const Hash_1000da10::key_compare&, const Hash_1000da10::allocator_type&);
