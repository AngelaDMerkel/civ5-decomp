// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"

// src: LIB 0x10005e10
typedef stdext::hash_map<std::string, int, StringHashCompare_10002420> Map_10005e10;
template int& Map_10005e10::operator[](const std::string&);
