// src: GUESS (confidence: medium) [0x00776ab0]
struct Node12_00776ab0
{
    unsigned int m_next;       // 0x00
    unsigned int m_prev : 31;  // 0x04
    unsigned int m_flag : 1;   // 0x04
    unsigned int m_pad08;      // 0x08
};

struct List12_00776ab0
{
    unsigned int m_pad00[2];   // 0x00
    Node12_00776ab0* m_pNodes; // 0x08

    void InsertAfter(unsigned int idx, unsigned int prev);
};

// src: GUESS (confidence: medium) [0x00776ab0]
void List12_00776ab0::InsertAfter(unsigned int idx, unsigned int prev)
{
    Node12_00776ab0* node = &m_pNodes[idx];
    if (prev == 0x0fffffff)
    {
        node->m_next = prev;
        node->m_prev = prev;
        return;
    }
    Node12_00776ab0* prevNode = &m_pNodes[prev];
    unsigned int next = prevNode->m_next;
    node->m_prev = prev;
    node->m_next = next;
    if (next != 0x0fffffff)
    {
        Node12_00776ab0* nextNode = &m_pNodes[next];
        nextNode->m_prev = idx;
    }
    prevNode->m_next = idx;
}
