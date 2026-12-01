// c5d-cflags: -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct Triple_00637a80
{
    int m_a;
    int m_b;
    int m_c;
};

// src: GUESS (confidence: low)
typedef bool (*TripleLess_00637a80)(const Triple_00637a80&, const Triple_00637a80&);

// std::_Med3 over Triple_00637a80 with a function-pointer predicate, emitted on its own.
template void std::_Med3<Triple_00637a80*, TripleLess_00637a80>(Triple_00637a80*, Triple_00637a80*, Triple_00637a80*, TripleLess_00637a80);
