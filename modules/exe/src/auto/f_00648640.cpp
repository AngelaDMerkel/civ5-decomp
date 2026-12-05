// c5d-cflags: -/GL
#include <algorithm>
#include <vector>

// src: GUESS (confidence: low)
struct Pair_00648640
{
    int m_a;
    int m_b;
};

// src: GUESS (confidence: low)
typedef bool (*PairLess_00648640)(Pair_00648640, Pair_00648640);

// std::_Med3 over Pair_00648640 with a function-pointer predicate, emitted on its own.
typedef std::vector<Pair_00648640>::iterator PairIter_00648640;
template void std::_Med3<PairIter_00648640, PairLess_00648640>(PairIter_00648640, PairIter_00648640, PairIter_00648640,
                                                               PairLess_00648640);
