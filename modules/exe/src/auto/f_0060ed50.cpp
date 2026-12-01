// src: GUESS (confidence: low)
struct PoolItem_0060ed50
{
    int m_prev;
    int m_next;
    char m_pad08[0xac - 8];
};

// src: GUESS (confidence: low)
struct Pool_0060ed50
{
    int m_00;
    int m_04;
    PoolItem_0060ed50* m_items; // +0x08
};

// src: GUESS (confidence: low)
class PoolList_0060ed50
{
public:
    // src: GUESS (confidence: medium) [0x0060ed50]
    void LinkAfter(int item, int after);

    Pool_0060ed50* m_pool;
};

void PoolList_0060ed50::LinkAfter(int item, int after)
{
    PoolItem_0060ed50* p = &m_pool->m_items[item];
    if (after == 0x0fffffff)
    {
        p->m_prev = p->m_next = after;
        return;
    }
    PoolItem_0060ed50* q = &m_pool->m_items[after];
    int next = q->m_next;
    p->m_prev = after;
    p->m_next = next;
    if (next != 0x0fffffff)
        m_pool->m_items[next].m_prev = item;
    q->m_next = item;
}
