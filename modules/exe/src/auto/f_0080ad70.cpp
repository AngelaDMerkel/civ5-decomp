// c5d-cflags: +/Od
// src: GUESS (confidence: low)
struct ListNode_0080ad70
{
    // src: GUESS (confidence: low)
    ListNode_0080ad70* m_next;
    // src: GUESS (confidence: low)
    ListNode_0080ad70* m_prev;
};

// src: GUESS (confidence: low)
struct ListOwner_0080ad70
{
    char m_pad0[0x120];
    // src: GUESS (confidence: low)
    int m_count;                    // +0x120
    // src: GUESS (confidence: low)
    ListNode_0080ad70* m_head;      // +0x124
    // src: GUESS (confidence: low)
    ListNode_0080ad70* m_tail;      // +0x128
};

// Unlinks node from the owner's doubly linked list.
// src: GUESS (confidence: low)
void __cdecl ListRemove_0080ad70(ListOwner_0080ad70* owner, ListNode_0080ad70* node)
{
    if (node == owner->m_head)
    {
        owner->m_head = node->m_next;
        if (owner->m_head == 0)
            owner->m_tail = 0;
    }
    else if (node == owner->m_tail)
    {
        owner->m_tail = node->m_prev;
    }
    if (node->m_prev != 0)
        node->m_prev->m_next = node->m_next;
    if (node->m_next != 0)
        node->m_next->m_prev = node->m_prev;
    owner->m_count--;
    if (owner->m_count < 0)
        owner->m_count = 0;
    node->m_next = 0;
    node->m_prev = 0;
}
