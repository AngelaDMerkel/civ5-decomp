// c5d-cflags: -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: GUESS (confidence: low)
struct ShuffleItem_005fdf00
{
    ShuffleItem_005fdf00(const ShuffleItem_005fdf00& o) : m_a(o.m_a), m_b(o.m_b), m_c(o.m_c), m_flag(o.m_flag) {}

    int m_a;
    int m_b;
    int m_c;
    bool m_flag;
};

// std::random_shuffle over ShuffleItem_005fdf00, emitted on its own.
void ForceShuffle_005fdf00(ShuffleItem_005fdf00* first, ShuffleItem_005fdf00* last)
{
    std::random_shuffle(first, last);
}
