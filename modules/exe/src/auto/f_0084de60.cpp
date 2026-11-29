// src: GUESS (confidence: low)
struct Pair_0084de60
{
    // src: GUESS (confidence: low)
    int m_first;
    // src: GUESS (confidence: low)
    int m_second;
};

// src: GUESS (confidence: medium) [0x0084de60]
Pair_0084de60* CopyPairs_0084de60(const Pair_0084de60* first, const Pair_0084de60* last, Pair_0084de60* dest)
{
    for (; first != last; ++first, ++dest)
        *dest = *first;
    return dest;
}
