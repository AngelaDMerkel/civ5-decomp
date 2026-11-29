// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>

// src: LIB 0x10007330
template stdext::_Hash<stdext::_Hmap_traits<std::string, unsigned int,
    stdext::hash_compare<std::string, std::less<std::string> >,
    std::allocator<std::pair<const std::string, unsigned int> >, false> >::size_type
stdext::_Hash<stdext::_Hmap_traits<std::string, unsigned int,
    stdext::hash_compare<std::string, std::less<std::string> >,
    std::allocator<std::pair<const std::string, unsigned int> >, false> >::_Hashval(
        const std::string&) const;
