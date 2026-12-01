// src: GUESS (confidence: medium) [0x00666360]
struct Pair_00666360
{
    int m_a;
    int m_b;
};

static inline void SwapIf_00666360(Pair_00666360* a, Pair_00666360* b)
{
    if (a != b)
    {
        Pair_00666360 tmp = *a;
        *a = *b;
        *b = tmp;
    }
}

// src: GUESS (confidence: medium) [0x00666360]
void Med3_00666360(Pair_00666360* first, Pair_00666360* mid, Pair_00666360* last)
{
    if (mid->m_b > first->m_b)
        SwapIf_00666360(mid, first);
    if (last->m_b > mid->m_b)
        SwapIf_00666360(last, mid);
    if (mid->m_b > first->m_b)
        SwapIf_00666360(mid, first);
}
