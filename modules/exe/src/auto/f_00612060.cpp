// src: GUESS (confidence: low)
struct ListNode_00612060 {
    int m_next;
    unsigned int m_prev : 31;
    unsigned int m_flag : 1;
    char m_08[0x28];
};

// src: GUESS (confidence: low)
struct NodeStore_00612060 {
    int m_00;
    int m_04;
    ListNode_00612060* m_nodes;
};

// src: GUESS (confidence: low)
struct NodeList_00612060 {
    NodeStore_00612060* m_store;

    void InsertBefore(int node, int before);
};

// src: GUESS (confidence: low) [0x00612060]
void NodeList_00612060::InsertBefore(int node, int before)
{
    ListNode_00612060& n = m_store->m_nodes[node];
    if (before == 0xfffffff)
    {
        n.m_next = before;
        n.m_prev = before;
        return;
    }
    ListNode_00612060& b = m_store->m_nodes[before];
    int prev = b.m_prev;
    n.m_next = before;
    n.m_prev = prev;
    if (prev != 0xfffffff)
        m_store->m_nodes[prev].m_next = node;
    b.m_prev = node;
}
