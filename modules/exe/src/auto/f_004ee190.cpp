// src: GUESS (confidence: low)
struct PoolSlot54_004ee190
{
    // src: GUESS (confidence: low)
    unsigned int m_live : 1;
    // src: GUESS (confidence: low)
    unsigned int m_next : 31;
    int m_04[20];

    bool IsLive() const { return m_live; }
};

// src: GUESS (confidence: low)
class SlotPool_004ee190
{
public:
    // src: GUESS (confidence: medium) [0x004ee190]
    bool Release(unsigned int index);

    // src: GUESS (confidence: low)
    unsigned int m_freeHead;
    // src: GUESS (confidence: low)
    int m_count;
    // src: GUESS (confidence: low)
    PoolSlot54_004ee190* m_slots;
};

bool SlotPool_004ee190::Release(unsigned int index)
{
    PoolSlot54_004ee190& slot = m_slots[index];
    if (!slot.IsLive())
        return false;
    if (index < m_freeHead)
    {
        slot.m_next = m_freeHead;
        m_count--;
        m_freeHead = index;
        return true;
    }
    PoolSlot54_004ee190& head = m_slots[m_freeHead];
    slot.m_next = head.m_next;
    head.m_next = index;
    m_count--;
    return true;
}
