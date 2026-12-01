// c5d-cflags: -/O2 -/Ob1 +/Od   (this part of the exe was built unoptimised)

// src: GUESS (confidence: low)
struct PoolHeader_00809df0
{
    int m_unk0;
    int m_unk4;
    // src: GUESS (confidence: low)
    int m_inUse;
    int m_unkC;
};

// src: GUESS (confidence: low)
struct PoolSlot_00809df0
{
    // src: GUESS (confidence: low)
    PoolHeader_00809df0* m_header;
    // src: GUESS (confidence: low)
    PoolSlot_00809df0* m_next;
    // src: GUESS (confidence: low)
    int m_free;
};

// src: GUESS (confidence: low)
struct Pool_00809df0
{
    int m_unk0;
    int m_unk4;
    // src: GUESS (confidence: low)
    int m_used;
    // src: GUESS (confidence: low)
    PoolSlot_00809df0* m_freeList;
};

// src: GUESS (confidence: medium) [0x00809df0]
void* PoolAlloc_00809df0(Pool_00809df0* pool)
{
    if (pool->m_freeList == 0)
        return 0;
    PoolSlot_00809df0* slot = pool->m_freeList;
    pool->m_freeList = pool->m_freeList->m_next;
    slot->m_free = 0;
    pool->m_used = pool->m_used + 1;
    slot->m_header->m_inUse = 1;
    return slot->m_header + 1;
}
