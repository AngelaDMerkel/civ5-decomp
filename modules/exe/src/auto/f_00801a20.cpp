// c5d-cflags: -/GL +/Od -/arch:SSE2 -/fp:fast
// qsort comparator: orders pointers to records by the float at offset 0x2c,
// largest first.

// src: GUESS (confidence: low)
struct SortRecord_00801a20 {
    char m_00[0x2c];
    float m_key;
};

// src: GUESS (confidence: medium) [0x00801a20]
int CompareKeyDescending_00801a20(const void* lhs, const void* rhs)
{
    SortRecord_00801a20* const* ppLeft = (SortRecord_00801a20* const*)lhs;
    SortRecord_00801a20* const* ppRight = (SortRecord_00801a20* const*)rhs;
    SortRecord_00801a20* a = *ppLeft;
    SortRecord_00801a20* b = *ppRight;
    if (a->m_key > b->m_key)
        return -1;
    if (a->m_key < b->m_key)
        return 1;
    return 0;
}
