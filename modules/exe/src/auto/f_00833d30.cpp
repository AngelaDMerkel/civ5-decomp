// src: GUESS (confidence: low) [0x009c89b4]
extern const char g_unk_009c89b4[];

// src: GUESS (confidence: low)
struct UnkEntry80_00833d30
{
    unsigned int m_flags0 : 28;
    // src: GUESS (confidence: low)
    unsigned int m_used : 1;
    unsigned int m_flags29 : 3;
    // src: GUESS (confidence: low)
    const void* m_type;
    int m_08;
    int m_0C;
    // src: GUESS (confidence: low)
    int m_a;
    int m_b;
    int m_c;
    char m_pad1c[0x80 - 0x1c];

    void MarkUsed() { m_used = 1; }
};

// src: GUESS (confidence: low)
class UnkEntryList_00833d30
{
public:
    // src: GUESS (confidence: low) [0x00833d30]
    int Add(int a, int b, int c);

    UnkEntry80_00833d30* m_entries;
    unsigned int m_count;
};

int UnkEntryList_00833d30::Add(int a, int b, int c)
{
    *(unsigned int*)&m_entries[m_count] = 0;
    m_entries[m_count].MarkUsed();
    m_entries[m_count].m_a = a;
    m_entries[m_count].m_b = b;
    m_entries[m_count].m_c = c;
    m_entries[m_count].m_type = g_unk_009c89b4;
    return m_count++;
}
