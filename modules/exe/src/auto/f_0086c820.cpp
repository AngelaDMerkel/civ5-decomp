// c5d-cflags: -/EHsc -/GL
// std::bitset<N>::_Xran, built with _HAS_EXCEPTIONS=0. Every instantiation folds onto this one body.

#include <bitset>

// src: LIB
template void std::bitset<32>::_Xran() const;
