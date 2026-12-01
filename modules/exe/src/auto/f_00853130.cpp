// src: GUESS (confidence: medium) [0x00853130]
struct Node16_00853130
{
    unsigned int m_next;       // 0x00
    unsigned int m_prev : 31;  // 0x04
    unsigned int m_flag : 1;   // 0x04
    unsigned int m_pad08[2];   // 0x08..0x0F (total 16)
};

struct Container_00853130
{
    unsigned int m_pad00[2];     // 0x00
    Node16_00853130* m_pNodes;   // 0x08
};

struct List_00853130
{
    Container_00853130* m_pContainer;

    void InsertAfter(unsigned int idx, unsigned int prev);
};

// src: GUESS (confidence: medium) [0x00853130]
void List_00853130::InsertAfter(unsigned int idx, unsigned int prev)
{
    Node16_00853130* node = &m_pContainer->m_pNodes[idx];
    if (prev == 0x0fffffff)
    {
        node->m_next = prev;
        node->m_prev = prev;
        return;
    }
    Node16_00853130* prevNode = &m_pContainer->m_pNodes[prev];
    unsigned int next = prevNode->m_next;
    node->m_prev = prev;
    node->m_next = next;
    if (next != 0x0fffffff)
    {
        Node16_00853130* nextNode = &m_pContainer->m_pNodes[next];
        nextNode->m_prev = idx;
    }
    prevNode->m_next = idx;
}
