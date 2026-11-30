// src: GUESS (confidence: low)
struct PoolNode_005c87a0 {
    unsigned char m_pad0[0x38];
    // src: GUESS (confidence: low)
    PoolNode_005c87a0* m_pNext;  // +0x38
};

// src: GUESS (confidence: low)
struct PoolBucket_005c87a0 {
    // src: GUESS (confidence: low)
    PoolNode_005c87a0* m_apLists[1];  // +0x0
    unsigned char m_pad4[0x10 - 4];
};

// src: GUESS (confidence: low)
struct NodePool_005c87a0 {
    unsigned char m_pad0[8];
    // src: GUESS (confidence: low)
    unsigned int m_uiNumBuckets;         // +0x08
    unsigned char m_padC[4];
    // src: GUESS (confidence: low)
    PoolNode_005c87a0* m_pFreeList;      // +0x10
    unsigned char m_pad14[0x20 - 0x14];
    // src: GUESS (confidence: low)
    PoolBucket_005c87a0 m_akBuckets[1];  // +0x20

    void ReleaseAll();
};

// src: GUESS (confidence: low) [0x005c87a0]
void NodePool_005c87a0::ReleaseAll()
{
    for (unsigned int i = 0; i < m_uiNumBuckets; ++i)
    {
        for (unsigned int j = 0; j < 1; ++j)
        {
            if (j == 0)
            {
                PoolNode_005c87a0* pHead = m_akBuckets[i].m_apLists[j];
                if (pHead != 0)
                {
                    PoolNode_005c87a0* pTail;
                    PoolNode_005c87a0* pNode = pHead;
                    do
                    {
                        pTail = pNode;
                        pNode = pNode->m_pNext;
                    } while (pNode != 0);
                    pTail->m_pNext = m_pFreeList;
                    m_pFreeList = pHead;
                }
                m_akBuckets[i].m_apLists[j] = 0;
            }
        }
    }
}
