// c5d-cflags: -/EHsc -/GL +/GS-
// c5d-pch: string
#include <hash_map>
#include <string>

// src: GUESS (confidence: low)
struct StringHashCompare_10007460 : public stdext::hash_compare<std::string, std::less<std::string> > {
};

typedef stdext::hash_map<std::string, unsigned int, StringHashCompare_10007460> ColumnMap_10007c60;

// src: LIB 0x10007c60
template unsigned int& ColumnMap_10007c60::operator[](const std::string&);
