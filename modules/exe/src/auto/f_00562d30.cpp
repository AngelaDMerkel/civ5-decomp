// src: GUESS (confidence: low)
struct ListNode_00562d30 {
    // src: GUESS (confidence: low)
    int m_iPrev;  // +0x0
    // src: GUESS (confidence: low)
    int m_iNext;  // +0x4
    unsigned char m_pad8[0x138 - 0x8];
};

// src: GUESS (confidence: low)
struct NodeList_00562d30 {
    unsigned char m_pad0[8];
    // src: GUESS (confidence: low)
    ListNode_00562d30* m_pNodes;  // +0x8

    void InsertAfter(int iNode, int iAfter);
};

// src: GUESS (confidence: low) [0x00562d30]
void NodeList_00562d30::InsertAfter(int iNode, int iAfter)
{
    ListNode_00562d30& kNode = m_pNodes[iNode];
    if (iAfter == 0x0fffffff)
    {
        kNode.m_iNext = iAfter;
        kNode.m_iPrev = iAfter;
        return;
    }
    ListNode_00562d30& kAfter = m_pNodes[iAfter];
    int iNext = kAfter.m_iNext;
    kNode.m_iPrev = iAfter;
    kNode.m_iNext = iNext;
    if (iNext != 0x0fffffff)
        m_pNodes[iNext].m_iPrev = iNode;
    kAfter.m_iNext = iNode;
}
