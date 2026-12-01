// src: GUESS (confidence: low)
struct PoolSlot14_0051bec0
{
    int m_00[4];
    // src: GUESS (confidence: low)
    unsigned int m_next : 31;
    // src: GUESS (confidence: low)
    unsigned int m_free : 1;
};

// src: GUESS (confidence: low)
class SlotPool_0051bec0
{
public:
    // src: GUESS (confidence: medium) [0x0051bec0]
    void Release(unsigned int index);

    // src: GUESS (confidence: low)
    unsigned int m_freeHead;
    // src: GUESS (confidence: low)
    int m_count;
    // src: GUESS (confidence: low)
    PoolSlot14_0051bec0* m_slots;
};

void SlotPool_0051bec0::Release(unsigned int index)
{
    PoolSlot14_0051bec0& slot = m_slots[index];
    slot.m_free = 1;
    if (index < m_freeHead)
    {
        slot.m_next = m_freeHead;
        m_count--;
        m_freeHead = index;
        return;
    }
    PoolSlot14_0051bec0& head = m_slots[m_freeHead];
    slot.m_next = head.m_next;
    head.m_next = index;
    m_count--;
}
