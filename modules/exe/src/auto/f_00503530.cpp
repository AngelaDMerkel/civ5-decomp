// src: GUESS (confidence: low)
struct ListNode_00503530
{
    int m_iNext;                 // +0x00
    unsigned int m_uiPrev : 31;  // +0x04
    unsigned int m_bFlag : 1;
};

// src: GUESS (confidence: low)
struct NodePool_00503530
{
    int m_i00;
    int m_i04;
    ListNode_00503530* m_pNodes;  // +0x08
};

// src: GUESS (confidence: low)
struct LinkedList_00503530
{
    NodePool_00503530* m_pPool;

    // src: GUESS (confidence: low) [0x00503530]
    void InsertAfter(int iIndex, int iAfter);
};

enum { INVALID_NODE_00503530 = 0x0fffffff };

void LinkedList_00503530::InsertAfter(int iIndex, int iAfter)
{
    ListNode_00503530* pNodes = m_pPool->m_pNodes;
    ListNode_00503530& kNode = pNodes[iIndex];
    if (iAfter == INVALID_NODE_00503530)
    {
        kNode.m_iNext = iAfter;
        kNode.m_uiPrev = iAfter;
        return;
    }
    ListNode_00503530& kAfter = pNodes[iAfter];
    int iNext = kAfter.m_iNext;
    kNode.m_uiPrev = iAfter;
    kNode.m_iNext = iNext;
    if (iNext != INVALID_NODE_00503530)
    {
        ListNode_00503530& kNext = m_pPool->m_pNodes[iNext];
        kNext.m_uiPrev = iIndex;
    }
    kAfter.m_iNext = iIndex;
}
