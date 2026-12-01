// src: GUESS (confidence: low) [0x009c89cc]
extern const char g_unk_009c89cc[];

// src: GUESS (confidence: low)
struct UnkEntry80_00833da0
{
    unsigned int m_flags0 : 30;
    // src: GUESS (confidence: low)
    unsigned int m_kind : 1;
    unsigned int m_flags31 : 1;
    // src: GUESS (confidence: low)
    const void* m_type;
    int m_08;
    int m_0C;
    // src: GUESS (confidence: low)
    int m_a;
    int m_b;
    char m_pad18[0x80 - 0x18];

    void MarkKind() { m_kind = 1; }
};

// src: GUESS (confidence: low)
class UnkEntryList_00833da0
{
public:
    // src: GUESS (confidence: low) [0x00833da0]
    int Add(int a, int b);

    UnkEntry80_00833da0* m_entries;
    unsigned int m_count;
};

int UnkEntryList_00833da0::Add(int a, int b)
{
    *(unsigned int*)&m_entries[m_count] = 0;
    m_entries[m_count].MarkKind();
    m_entries[m_count].m_a = a;
    m_entries[m_count].m_b = b;
    m_entries[m_count].m_type = g_unk_009c89cc;
    return m_count++;
}
