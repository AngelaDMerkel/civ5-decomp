// c5d-cflags: -/GL
#include <algorithm>

// src: GUESS (confidence: low)
struct Pair_00639e80
{
    int m_a;
    int m_b;
};

// src: GUESS (confidence: low)
typedef bool (*PairLess_00639e80)(Pair_00639e80, Pair_00639e80);

// std::_Insertion_sort1 over Pair_00639e80 with a function-pointer predicate, emitted on its own.
template void std::_Insertion_sort<Pair_00639e80*, PairLess_00639e80>(Pair_00639e80*, Pair_00639e80*, PairLess_00639e80);
