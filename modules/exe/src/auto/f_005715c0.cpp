// c5d-cflags: -/EHsc -/GL
// std::get_temporary_buffer for a 64-byte element (stable_sort's buffer).

#include <memory>

// src: GUESS (confidence: low)
struct Block64_005715c0
{
    int m_ai[16];
};

// src: LIB
template std::pair<Block64_005715c0*, ptrdiff_t> std::get_temporary_buffer<Block64_005715c0>(ptrdiff_t);
