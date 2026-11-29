// c5d-cflags: -/EHsc -/GL
// c5d-pch: ostream
#include <ostream>

// src: LIB 0x10003150
template std::basic_ostream<char, std::char_traits<char> >& std::operator<<(
    std::basic_ostream<char, std::char_traits<char> >&, const char*);
