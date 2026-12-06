// c5d-cflags: -/EHsc -/GL
// std::deque<T>::_Xlen, built with _HAS_EXCEPTIONS=0. Every instantiation folds onto this one body.

#include <deque>

// src: LIB
template void std::deque<int>::_Xlen();
