// c5d-cflags: -/GL -/EHsc +/GS-
// c5d-pch: string vector
#include <string>
#include <vector>
#include <utility>

typedef std::pair<std::string, std::string> StringPair_007cda80;

// src: LIB
template StringPair_007cda80* std::_Uninit_move<StringPair_007cda80*, StringPair_007cda80*, std::allocator<StringPair_007cda80> >(
    StringPair_007cda80*, StringPair_007cda80*, StringPair_007cda80*,
    std::allocator<StringPair_007cda80>&, std::_Swap_move_tag, std::_Range_checked_iterator_tag);
