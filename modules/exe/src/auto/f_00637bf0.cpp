// c5d-cflags: -/GL -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct Pair8_00637bf0
{
    int m_a;
    int m_b;
};

// src: GUESS (confidence: low)
typedef bool (*PairLess_00637bf0)(Pair8_00637bf0, Pair8_00637bf0);

// std::_Med3 over Pair8_00637bf0 with a function-pointer predicate, emitted on its own.
template void std::_Med3<Pair8_00637bf0*, PairLess_00637bf0>(Pair8_00637bf0*, Pair8_00637bf0*, Pair8_00637bf0*, PairLess_00637bf0);
