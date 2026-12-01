// src: GUESS (confidence: medium) [0x005a00f0]
struct Node116_005a00f0
{
    unsigned int m_next;       // 0x00
    unsigned int m_prev : 31;  // 0x04
    unsigned int m_flag : 1;   // 0x04
    unsigned int m_pad08[27];  // 0x08..0x73 (total 0x74)
};

struct Container_005a00f0
{
    unsigned int m_pad00[2];     // 0x00
    Node116_005a00f0* m_pNodes;  // 0x08
};

struct List_005a00f0
{
    Container_005a00f0* m_pContainer;

    void InsertAfter(unsigned int idx, unsigned int prev);
};

// src: GUESS (confidence: medium) [0x005a00f0]
void List_005a00f0::InsertAfter(unsigned int idx, unsigned int prev)
{
    Node116_005a00f0* node = &m_pContainer->m_pNodes[idx];
    if (prev == 0x0fffffff)
    {
        node->m_next = prev;
        node->m_prev = prev;
        return;
    }
    Node116_005a00f0* prevNode = &m_pContainer->m_pNodes[prev];
    unsigned int next = prevNode->m_next;
    node->m_prev = prev;
    node->m_next = next;
    if (next != 0x0fffffff)
    {
        Node116_005a00f0* nextNode = &m_pContainer->m_pNodes[next];
        nextNode->m_prev = idx;
    }
    prevNode->m_next = idx;
}
