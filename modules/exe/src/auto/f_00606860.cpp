// src: GUESS (confidence: low)
struct ChunkNode_00606860 {
    unsigned char m_pad0[4];
    // src: GUESS (confidence: low)
    int m_iNext;                     // +0x4
    // src: GUESS (confidence: low)
    unsigned int m_uiCount : 31;     // +0x8
    unsigned int m_uiFlag : 1;
    unsigned char m_padC[0xfc - 0xc];
};

// src: GUESS (confidence: low)
struct ChunkPool_00606860 {
    unsigned char m_pad0[8];
    // src: GUESS (confidence: low)
    ChunkNode_00606860* m_pNodes;   // +0x8
};

// src: GUESS (confidence: low)
struct ChunkIterator_00606860 {
    // src: GUESS (confidence: low)
    ChunkPool_00606860** m_ppPool;  // +0x0
    // src: GUESS (confidence: low)
    unsigned int m_uiCount;   // +0x4
    // src: GUESS (confidence: low)
    int m_iNode;              // +0x8
    // src: GUESS (confidence: low)
    unsigned int m_uiIndex;   // +0xc

    void Advance()
    {
        ++m_uiIndex;
        if (m_uiIndex >= m_uiCount)
        {
            ChunkNode_00606860* pNodes = (*m_ppPool)->m_pNodes;
            int iNext = pNodes[m_iNode].m_iNext;
            m_uiIndex = 0;
            if (iNext == 0x0fffffff)
            {
                m_iNode = iNext;
                m_uiCount = 0;
            }
            else
            {
                m_iNode = iNext;
                m_uiCount = (*m_ppPool)->m_pNodes[iNext].m_uiCount;
            }
        }
    }
};

// src: GUESS (confidence: low) [0x00606860]
void AdvanceBy_00606860(ChunkIterator_00606860* pIterator, unsigned int uiSteps)
{
    for (; uiSteps > 0; --uiSteps)
        pIterator->Advance();
}
