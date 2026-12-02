// src: GUESS (confidence: low)
struct SortEntry_00591290
{
    // src: GUESS (confidence: low)
    unsigned int m_primary;
    // src: GUESS (confidence: low)
    unsigned int m_secondary;
    char m_pad8[8];

    bool operator<(const SortEntry_00591290& other) const
    {
        if (m_primary != other.m_primary)
            return m_primary < other.m_primary;
        return m_secondary < other.m_secondary;
    }
};

// src: GUESS (confidence: low)
struct SortArray_00591290
{
    // src: GUESS (confidence: low)
    SortEntry_00591290* m_entries;
};

// src: GUESS (confidence: low)
int __stdcall MedianOfThree_00591290(const SortArray_00591290& arr, int a, int b, int c)
{
    const SortEntry_00591290* e = arr.m_entries;
    if (e[a] < e[b])
    {
        if (e[b] < e[c])
            return b;
        if (e[a] < e[c])
            return c;
        return a;
    }
    if (e[c] < e[b])
        return b;
    if (e[c] < e[a])
        return c;
    return a;
}
