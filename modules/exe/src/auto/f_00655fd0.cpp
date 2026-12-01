// src: GUESS (confidence: medium) [0x00655fd0]
struct Node24_00655fd0
{
    unsigned int m_next;       // 0x00
    unsigned int m_prev : 31;  // 0x04
    unsigned int m_flag : 1;   // 0x04
    unsigned int m_pad08[4];   // 0x08..0x17
};

struct List24_00655fd0
{
    unsigned int m_pad00[2];   // 0x00
    Node24_00655fd0* m_pNodes; // 0x08

    void InsertAfter(unsigned int idx, unsigned int prev);
};

// src: GUESS (confidence: medium) [0x00655fd0]
void List24_00655fd0::InsertAfter(unsigned int idx, unsigned int prev)
{
    Node24_00655fd0* node = &m_pNodes[idx];
    if (prev == 0x0fffffff)
    {
        node->m_next = prev;
        node->m_prev = prev;
        return;
    }
    Node24_00655fd0* prevNode = &m_pNodes[prev];
    unsigned int next = prevNode->m_next;
    node->m_prev = prev;
    node->m_next = next;
    if (next != 0x0fffffff)
    {
        Node24_00655fd0* nextNode = &m_pNodes[next];
        nextNode->m_prev = idx;
    }
    prevNode->m_next = idx;
}
