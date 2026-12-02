// c5d-cflags: -/arch:SSE2 +/arch:SSE
// src: GUESS (confidence: low)
struct Rect16_006888e0
{
    int m_values[4];
};

// src: GUESS (confidence: low)
struct DrawRange_006888e0
{
    Rect16_006888e0 m_rect;          // +0x00
    int m_owner;                     // +0x10
    int m_80count;                   // +0x14
    int m_count;                     // +0x18
    unsigned short m_start;          // +0x1c
    unsigned short m_flags;          // +0x1e
};

// src: GUESS (confidence: low)
struct DrawCommand_006888e0
{
    int m_a;                         // +0x00
    int m_b;                         // +0x04
    short m_c;                       // +0x08
    short m_d;                       // +0x0a
    unsigned short m_range;          // +0x0c
    unsigned short m_e;              // +0x0e
};

// src: GUESS (confidence: low)
class DrawBatch_006888e0
{
public:
    void AddCommand(const Rect16_006888e0& rect, int a, int b, short c, short d, unsigned char e);

private:
    // src: GUESS (confidence: low)
    int m_owner;                     // +0x00
    char m_pad4[0x114 - 4];
    // src: GUESS (confidence: low)
    DrawCommand_006888e0* m_commands;  // +0x114
    // src: GUESS (confidence: low)
    unsigned int m_commandCount;     // +0x118
    char m_pad11c[0x128 - 0x11c];
    // src: GUESS (confidence: low)
    DrawRange_006888e0* m_ranges;      // +0x128
    // src: GUESS (confidence: low)
    unsigned int m_rangeCount;       // +0x12c
    char m_pad130[0x138 - 0x130];
    // src: GUESS (confidence: low)
    int m_end;                       // +0x138
    // src: GUESS (confidence: low)
    int m_start;                     // +0x13c
};

// src: GUESS (confidence: low)
void DrawBatch_006888e0::AddCommand(const Rect16_006888e0& rect, int a, int b, short c, short d, unsigned char e)
{
    DrawRange_006888e0& range = m_ranges[m_rangeCount];
    range.m_start = (unsigned short)m_start;
    range.m_count = m_end - m_start;
    range.m_flags = 0;
    range.m_owner = m_owner;
    range.m_rect = rect;
    unsigned int rangeIndex = m_rangeCount++;

    DrawCommand_006888e0& cmd = m_commands[m_commandCount];
    cmd.m_range = (unsigned short)rangeIndex;
    cmd.m_c = c;
    cmd.m_d = d;
    cmd.m_e = e;
    cmd.m_b = b;
    cmd.m_a = a;
    ++m_commandCount;
}
