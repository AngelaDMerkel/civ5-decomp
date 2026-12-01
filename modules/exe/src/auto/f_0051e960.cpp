// src: GUESS (confidence: low)
struct BlockEntry_0051e960
{
    // src: GUESS (confidence: low)
    unsigned int m_prev : 31;
    unsigned int m_flag0 : 1;
    // src: GUESS (confidence: low)
    int m_next;
    // src: GUESS (confidence: low)
    unsigned int m_count : 31;
    unsigned int m_flag8 : 1;
    int m_0C[12];
};

// src: GUESS (confidence: low)
struct BlockTable_0051e960
{
    int m_00;
    int m_04;
    // src: GUESS (confidence: low)
    BlockEntry_0051e960* m_entries;
};

// src: GUESS (confidence: low)
struct BlockOwner_0051e960
{
    BlockTable_0051e960* m_table;
    int m_04;
    int m_08;
    // src: GUESS (confidence: low)
    int m_lastBlock;
};

// src: GUESS (confidence: low)
class BlockIterator_0051e960
{
public:
    // src: GUESS (confidence: medium) [0x0051e960]
    BlockIterator_0051e960& Prev();

    BlockOwner_0051e960* m_owner;
    // src: GUESS (confidence: low)
    unsigned int m_count;
    // src: GUESS (confidence: low)
    int m_block;
    // src: GUESS (confidence: low)
    unsigned int m_index;
};

BlockIterator_0051e960& BlockIterator_0051e960::Prev()
{
    if (m_index > 0)
    {
        m_index--;
        return *this;
    }
    int block;
    if (m_block == 0xfffffff)
    {
        block = m_owner->m_lastBlock;
    }
    else
    {
        block = m_owner->m_table->m_entries[m_block].m_prev;
        if (block == 0xfffffff)
        {
            m_index = 0;
            m_count = 0;
            m_block = block;
            return *this;
        }
    }
    m_block = block;
    m_count = m_owner->m_table->m_entries[block].m_count;
    m_index = m_count - 1;
    return *this;
}
