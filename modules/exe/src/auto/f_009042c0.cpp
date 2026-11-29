// src: GUESS (confidence: low)
struct Counter_009042c0
{
    char m_pad0[9];
    // src: GUESS (confidence: low)
    bool m_relative;
    char m_pad1[2];
    // src: GUESS (confidence: low)
    int m_pos;
    // src: GUESS (confidence: low)
    int m_base;
};

// src: GUESS (confidence: low) [0x009042c0]
int __fastcall Advance_009042c0(Counter_009042c0* counter, int delta)
{
    int result = counter->m_relative ? counter->m_base + counter->m_pos : 1;
    counter->m_pos += delta;
    return result;
}
