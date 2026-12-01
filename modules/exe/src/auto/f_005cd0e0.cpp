// src: GUESS (confidence: medium) [0x005cd0e0]
struct Node20_005cd0e0
{
    unsigned int m_next;       // 0x00
    unsigned int m_prev : 31;  // 0x04
    unsigned int m_flag : 1;   // 0x04
    unsigned int m_pad08[3];   // 0x08..0x13
};

struct List20_005cd0e0
{
    unsigned int m_pad00[2];   // 0x00
    Node20_005cd0e0* m_pNodes; // 0x08

    void InsertAfter(unsigned int idx, unsigned int prev);
};

// src: GUESS (confidence: medium) [0x005cd0e0]
void List20_005cd0e0::InsertAfter(unsigned int idx, unsigned int prev)
{
    Node20_005cd0e0* node = &m_pNodes[idx];
    if (prev == 0x0fffffff)
    {
        node->m_next = prev;
        node->m_prev = prev;
        return;
    }
    Node20_005cd0e0* prevNode = &m_pNodes[prev];
    unsigned int next = prevNode->m_next;
    node->m_prev = prev;
    node->m_next = next;
    if (next != 0x0fffffff)
    {
        Node20_005cd0e0* nextNode = &m_pNodes[next];
        nextNode->m_prev = idx;
    }
    prevNode->m_next = idx;
}
