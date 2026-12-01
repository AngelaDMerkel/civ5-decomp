// src: GUESS (confidence: low) [0x009c8990]
extern const char g_unk_009c8990[];

// src: GUESS (confidence: low)
struct UnkEntry80_00833cd0
{
    unsigned int m_flags0 : 28;
    // src: GUESS (confidence: low)
    unsigned int m_kind : 2;
    unsigned int m_flags30 : 2;
    // src: GUESS (confidence: low)
    const void* m_type;
    int m_08;
    int m_0C;
    // src: GUESS (confidence: low)
    int m_a;
    int m_b;
    char m_pad18[0x80 - 0x18];

    void MarkKind() { m_kind = 3; }
};

// src: GUESS (confidence: low)
class UnkEntryList_00833cd0
{
public:
    // src: GUESS (confidence: low) [0x00833cd0]
    int Add(int a, int b);

    UnkEntry80_00833cd0* m_entries;
    unsigned int m_count;
};

int UnkEntryList_00833cd0::Add(int a, int b)
{
    *(unsigned int*)&m_entries[m_count] = 0;
    m_entries[m_count].MarkKind();
    m_entries[m_count].m_a = a;
    m_entries[m_count].m_b = b;
    m_entries[m_count].m_type = g_unk_009c8990;
    return m_count++;
}
