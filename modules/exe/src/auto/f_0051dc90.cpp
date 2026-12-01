// src: GUESS (confidence: low)
struct BlockEntry_0051dc90
{
    int m_00;
    // src: GUESS (confidence: low)
    int m_next;
    // src: GUESS (confidence: low)
    unsigned int m_count : 31;
    unsigned int m_flag : 1;
    int m_0C[12];
};

// src: GUESS (confidence: low)
struct BlockTable_0051dc90
{
    int m_00;
    int m_04;
    // src: GUESS (confidence: low)
    BlockEntry_0051dc90* m_entries;
};

// src: GUESS (confidence: low)
struct BlockOwner_0051dc90
{
    BlockTable_0051dc90* m_table;
};

// src: GUESS (confidence: low)
class BlockIterator_0051dc90
{
public:
    // src: GUESS (confidence: medium) [0x0051dc90]
    BlockIterator_0051dc90& Next();

    BlockOwner_0051dc90* m_owner;
    // src: GUESS (confidence: low)
    unsigned int m_count;
    // src: GUESS (confidence: low)
    int m_block;
    // src: GUESS (confidence: low)
    unsigned int m_index;
};

BlockIterator_0051dc90& BlockIterator_0051dc90::Next()
{
    if (++m_index >= m_count)
    {
        int next = m_owner->m_table->m_entries[m_block].m_next;
        if (next == 0xfffffff)
        {
            m_block = next;
            m_index = 0;
            m_count = 0;
        }
        else
        {
            m_block = next;
            m_index = 0;
            m_count = m_owner->m_table->m_entries[next].m_count;
        }
    }
    return *this;
}
