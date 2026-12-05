// c5d-cflags: -/O2 -/Ob1 +/Od
// src: GUESS (confidence: low)
struct PoolBlock_00809ee0
{
    int m_pad00[2];
    int m_inUse;        // +0x08
    int m_pad0c;
    char m_data[4];     // +0x10
};

// src: GUESS (confidence: low)
struct PoolNode_00809ee0
{
    PoolBlock_00809ee0* m_block;    // +0x00
    PoolNode_00809ee0* m_next;      // +0x04
    PoolNode_00809ee0* m_prev;      // +0x08
};

// src: GUESS (confidence: low)
struct BlockPool_00809ee0
{
    int m_pad00;
    int m_capacity;                 // +0x04
    int m_used;                     // +0x08
    PoolNode_00809ee0* m_free;      // +0x0c
};

// src: GUESS (confidence: low) [0x00809ee0]
int PoolTake_00809ee0(void** out, BlockPool_00809ee0* pool, int count)
{
    PoolNode_00809ee0* start;
    int i;
    PoolNode_00809ee0* node;
    if (count <= 0)
        return 0;
    if (pool == 0)
        return 0;
    if (pool->m_free == 0)
        return 0;
    if (count > pool->m_capacity - pool->m_used)
        count = pool->m_capacity - pool->m_used;
    node = pool->m_free;
    start = node;
    for (i = 0; i < count; i++)
    {
        out[i] = node->m_block->m_data;
        node->m_block->m_inUse = 1;
        node = node->m_next;
    }
    pool->m_free = node;
    if (pool->m_free != 0)
        pool->m_free->m_prev = 0;
    pool->m_used += count;
    return count;
}
