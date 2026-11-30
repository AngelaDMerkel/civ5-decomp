// c5d-cflags: -/GL
// Constructor of a table of 16 zeroed entries with a count.

// src: GUESS (confidence: low)
struct Block_008515c0
{
    int m_values[8];
};

// src: GUESS (confidence: low)
struct Entry_008515c0
{
    Entry_008515c0() : m_block(), m_e(0), m_f(0) {}

    Block_008515c0 m_block;
    int m_e;
    int m_f;
};

// src: GUESS (confidence: low)
class Table_008515c0
{
public:
    // src: GUESS (confidence: low) [0x008515c0]
    Table_008515c0();

    int m_00;
    // src: GUESS (confidence: low)
    Entry_008515c0 m_entries[16];  // +0x004
    // src: GUESS (confidence: low)
    int m_count;                   // +0x284
};

Table_008515c0::Table_008515c0()
    : m_count(0)
{
}
