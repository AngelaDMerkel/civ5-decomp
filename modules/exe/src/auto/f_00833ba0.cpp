// src: GUESS (confidence: low)
struct UnkEntry80_00833ba0
{
    char m_pad0[0x5c];
    // src: GUESS (confidence: low)
    int m_value5C;
    char m_pad60[0x20];
};

// src: GUESS (confidence: low)
class UnkEntryWriter_00833ba0
{
public:
    // src: GUESS (confidence: low) [0x00833ba0]
    int Commit();

    // src: GUESS (confidence: low)
    UnkEntry80_00833ba0* m_entries;
    // src: GUESS (confidence: low)
    unsigned int m_count;
    int m_08;
    // src: GUESS (confidence: low)
    int m_pending;
    int m_10;
    int m_14;
    // src: GUESS (confidence: low)
    bool m_open;
};

int UnkEntryWriter_00833ba0::Commit()
{
    m_entries[m_count].m_value5C = m_pending;
    m_open = false;
    return m_count++;
}
