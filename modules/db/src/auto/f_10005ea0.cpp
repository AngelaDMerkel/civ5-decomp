// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"

// src: LIB 0x10005ea0
typedef stdext::hash_map<std::string, unsigned int, StringHashCompare_10002420> Map_10005ea0;
template unsigned int& Map_10005ea0::operator[](const std::string&);
