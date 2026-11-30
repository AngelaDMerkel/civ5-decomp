// src: GUESS (confidence: low)
struct ChunkNode_0060eed0 {
    unsigned char m_pad0[4];
    // src: GUESS (confidence: low)
    int m_iNext;                     // +0x4
    // src: GUESS (confidence: low)
    unsigned int m_uiCount : 31;     // +0x8
    unsigned int m_uiFlag : 1;
    unsigned char m_padC[0xac - 0xc];
};

// src: GUESS (confidence: low)
struct ChunkPool_0060eed0 {
    unsigned char m_pad0[8];
    // src: GUESS (confidence: low)
    ChunkNode_0060eed0* m_pNodes;   // +0x8
};

// src: GUESS (confidence: low)
struct ChunkIterator_0060eed0 {
    // src: GUESS (confidence: low)
    ChunkPool_0060eed0** m_ppPool;  // +0x0
    // src: GUESS (confidence: low)
    unsigned int m_uiCount;   // +0x4
    // src: GUESS (confidence: low)
    int m_iNode;              // +0x8
    // src: GUESS (confidence: low)
    unsigned int m_uiIndex;   // +0xc

    ChunkIterator_0060eed0& Advance();
};

// src: GUESS (confidence: low) [0x0060eed0]
ChunkIterator_0060eed0& ChunkIterator_0060eed0::Advance()
{
    ++m_uiIndex;
    if (m_uiIndex >= m_uiCount)
    {
        int iNext = (*m_ppPool)->m_pNodes[m_iNode].m_iNext;
        if (iNext == 0x0fffffff)
        {
            m_iNode = iNext;
            m_uiIndex = 0;
            m_uiCount = 0;
        }
        else
        {
            m_iNode = iNext;
            m_uiIndex = 0;
            m_uiCount = (*m_ppPool)->m_pNodes[iNext].m_uiCount;
        }
    }
    return *this;
}
