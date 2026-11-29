// c5d-cflags: -/EHsc
#include <hash_map>
#include <string>
namespace Database { class Results; }
// src: LIB 0x1000d660
template stdext::_Hash<stdext::_Hmap_traits<std::string, Database::Results*,
    stdext::hash_compare<std::string, std::less<std::string> >,
    std::allocator<std::pair<const std::string, Database::Results*> >, false> >::~_Hash();
