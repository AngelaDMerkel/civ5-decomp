// c5d-cflags: -/EHsc -/D_HAS_EXCEPTIONS=0 +/D_HAS_EXCEPTIONS=1
#include <vector>

// The linker folded every vector's _Xlen built under /GL into this one copy, so the
// element type is a stand-in.
// src: GUESS (confidence: low)
struct Elem_100041a0 {
    int m_value;
};

// src: LIB 0x100041a0
template void std::vector<Elem_100041a0>::_Xlen();
