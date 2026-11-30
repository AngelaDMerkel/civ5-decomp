// src: GUESS (confidence: low)
struct Pair_0060ea80 {
    int m_iA;
    int m_iB;
};

// src: GUESS (confidence: low)
struct PairList_0060ea80 {
    unsigned char m_pad0[8];
    // src: GUESS (confidence: low)
    unsigned int m_uiCount : 31;     // +0x08
    unsigned int m_uiFlag : 1;
    // src: GUESS (confidence: low)
    Pair_0060ea80 m_akPairs[1];      // +0x0c

    void RemoveAt(unsigned int uiIndex);
};

// src: GUESS (confidence: low) [0x0060ea80]
void PairList_0060ea80::RemoveAt(unsigned int uiIndex)
{
    --m_uiCount;
    for (; uiIndex <= m_uiCount; ++uiIndex)
        m_akPairs[uiIndex] = m_akPairs[uiIndex + 1];
}
