// Binary searches over a sorted array of 28-byte records keyed by an unsigned
// value at offset 0x0c.

// src: GUESS (confidence: low)
struct SortedRecord_00571800 {
    int m_00;
    int m_04;
    int m_08;
    unsigned int m_key;
    int m_10;
    int m_14;
    int m_18;
};

// src: GUESS (confidence: medium) [0x00571800]
SortedRecord_00571800* UpperBoundByKey_00571800(SortedRecord_00571800* first, SortedRecord_00571800* last,
                                               const SortedRecord_00571800& val)
{
    int count = last - first;
    while (0 < count)
    {
        int half = count / 2;
        SortedRecord_00571800* mid = first + half;
        if (!(val.m_key < mid->m_key))
        {
            first = mid + 1;
            count -= half + 1;
        }
        else
            count = half;
    }
    return first;
}
