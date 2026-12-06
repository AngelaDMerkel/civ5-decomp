// c5d-cflags: -/O2 -/Ob1 +/Od

// src: GUESS (confidence: medium) [0x008a3590]
extern int __cdecl GetGlobal_008a3590();

struct PoolHeader_00809bc0;

// src: GUESS (confidence: low)
struct PoolItem_00809bc0
{
    struct PoolNode_00809bc0* m_node;
    PoolHeader_00809bc0* m_header;
};

// src: GUESS (confidence: low)
struct PoolNode_00809bc0
{
    PoolItem_00809bc0* m_item;
    PoolNode_00809bc0* m_next;
    int m_08;
    int m_0c;
};

// src: GUESS (confidence: low)
struct PoolHeader_00809bc0
{
    int m_itemSize;
    int m_count;
    int m_08;
    PoolNode_00809bc0* m_head;
    int m_10;
    char* m_data;
    int m_18;
    int m_1c;
};

// src: GUESS (confidence: low) [0x00809bc0]
int __cdecl InitPool_00809bc0(PoolHeader_00809bc0** out, int unused, int count, int itemSize, char* mem)
{
    int alignBytes;
    PoolHeader_00809bc0* table;
    PoolNode_00809bc0* nodeStart;
    char* payload;
    PoolNode_00809bc0* lastLink;
    int index;
    PoolNode_00809bc0* link;
    PoolItem_00809bc0* object;

    alignBytes = GetGlobal_008a3590();
    itemSize = (itemSize + alignBytes - 1) & ~(alignBytes - 1);
    *out = 0;
    table = (PoolHeader_00809bc0*)mem;
    mem += sizeof(PoolHeader_00809bc0);
    table->m_itemSize = itemSize;
    nodeStart = (PoolNode_00809bc0*)mem;
    payload = mem + count * sizeof(PoolNode_00809bc0);
    table->m_data = payload;
    table->m_18 = 0;
    lastLink = 0;
    itemSize += 0x10;
    for (index = 0; index < count; index++) {
        link = &nodeStart[index];
        link->m_next = 0;
        link->m_item = (PoolItem_00809bc0*)(payload + itemSize * index);
        if (table->m_head == 0) {
            table->m_head = link;
            lastLink = link;
        } else {
            lastLink->m_next = link;
            lastLink = link;
        }
        object = link->m_item;
        object->m_node = link;
        object->m_header = table;
        table->m_count++;
    }
    *out = table;
    return 0;
}
