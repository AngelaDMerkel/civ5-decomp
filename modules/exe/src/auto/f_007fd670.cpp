// c5d-cflags: +/Od
// Copies out one 32-byte entry of a table by index; -1 when the index is out of range.

// src: GUESS (confidence: low)
struct Entry_007fd670
{
    int m_data[8];
};

// src: GUESS (confidence: low)
struct Table_007fd670
{
    char m_pad000[0x114];
    // src: GUESS (confidence: low)
    int m_count;                    // +0x114
    // src: GUESS (confidence: low)
    Entry_007fd670* m_entries;      // +0x118
};

// src: GUESS (confidence: medium) [0x007fd670]
int GetEntry_007fd670(Table_007fd670* table, int index, Entry_007fd670* entry)
{
    if (index < 0 || index >= table->m_count)
        return -1;
    *entry = table->m_entries[index];
    return 0;
}
