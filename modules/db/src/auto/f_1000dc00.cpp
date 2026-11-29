// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <hash_map>
#include <string>
#include "Database/StringHashCompare_10002420.h"
namespace Database { class Results; }

// src: LIB 0x1000dc00
typedef stdext::hash_map<std::string, Database::Results*, StringHashCompare_10002420> Map_1000dc00;
template Database::Results*& Map_1000dc00::operator[](const std::string&);
