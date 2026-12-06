// c5d-cflags: -/EHsc -/GL
// std::vector<T>::_Xlen, built with _HAS_EXCEPTIONS=0. Every vector
// instantiation folds onto this one body.

#include <vector>

// src: LIB
template void std::vector<int>::_Xlen();
