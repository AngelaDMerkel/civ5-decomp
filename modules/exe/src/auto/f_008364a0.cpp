// src: GUESS (confidence: low)
struct PoolEntry_008364a0
{
    unsigned int m_uNext;
    unsigned int m_uPad : 31;
    unsigned int m_bFree : 1;

    bool IsFree() const { return m_bFree; }
    char m_pad08[0xa8];
};

// src: GUESS (confidence: low)
class Pool_008364a0
{
public:
    // src: GUESS (confidence: low) [0x008364a0]
    bool Release(unsigned int index);

    unsigned int m_uFreeHead;
    int m_iUsed;
    PoolEntry_008364a0* m_pEntries;
};

bool Pool_008364a0::Release(unsigned int index)
{
    PoolEntry_008364a0& e = m_pEntries[index];
    if (!e.IsFree())
        return false;
    if (index < m_uFreeHead) {
        e.m_uNext = m_uFreeHead;
        m_iUsed--;
        m_uFreeHead = index;
        return true;
    }
    PoolEntry_008364a0& head = m_pEntries[m_uFreeHead];
    e.m_uNext = head.m_uNext;
    head.m_uNext = index;
    m_iUsed--;
    return true;
}
