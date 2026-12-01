// src: GUESS (confidence: medium) [0x00589bd0]
struct Node12_00589bd0
{
    unsigned int m_next;       // 0x00
    unsigned int m_prev : 31;  // 0x04
    unsigned int m_flag : 1;   // 0x04
    unsigned int m_pad08;      // 0x08
};

struct List12_00589bd0
{
    unsigned int m_pad00[2];   // 0x00
    Node12_00589bd0* m_pNodes; // 0x08

    void InsertBefore(unsigned int idx, unsigned int next);
};

// src: GUESS (confidence: medium) [0x00589bd0]
void List12_00589bd0::InsertBefore(unsigned int idx, unsigned int next)
{
    Node12_00589bd0* node = &m_pNodes[idx];
    if (next == 0x0fffffff)
    {
        node->m_next = next;
        node->m_prev = next;
        return;
    }
    Node12_00589bd0* nextNode = &m_pNodes[next];
    unsigned int prev = nextNode->m_prev;
    node->m_next = next;
    node->m_prev = prev;
    if (prev != 0x0fffffff)
        m_pNodes[prev].m_next = idx;
    nextNode->m_prev = idx;
}
