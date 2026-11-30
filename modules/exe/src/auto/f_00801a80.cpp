// c5d-cflags: -/GL +/Od -/arch:SSE2 -/fp:fast
// qsort comparator: orders pointers to records by the float at offset 0x2c,
// smallest first.

// src: GUESS (confidence: low)
struct SortRecord_00801a80 {
    char m_00[0x2c];
    float m_key;
};

// src: GUESS (confidence: medium) [0x00801a80]
int CompareKeyAscending_00801a80(const void* lhs, const void* rhs)
{
    SortRecord_00801a80* const* ppLeft = (SortRecord_00801a80* const*)lhs;
    SortRecord_00801a80* const* ppRight = (SortRecord_00801a80* const*)rhs;
    SortRecord_00801a80* a = *ppLeft;
    SortRecord_00801a80* b = *ppRight;
    if (a->m_key > b->m_key)
        return 1;
    if (a->m_key < b->m_key)
        return -1;
    return 0;
}
