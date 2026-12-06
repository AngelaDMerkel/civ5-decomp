// c5d-cflags: -/GL -/EHsc +/GS-
// c5d-pch: string vector
#include <string>
#include <vector>

// src: LIB
template std::string* std::_Uninit_move<std::vector<std::string>::iterator, std::string*, std::allocator<std::string> >(
    std::vector<std::string>::iterator, std::vector<std::string>::iterator, std::string*,
    std::allocator<std::string>&, std::_Swap_move_tag, std::_Range_checked_iterator_tag);
