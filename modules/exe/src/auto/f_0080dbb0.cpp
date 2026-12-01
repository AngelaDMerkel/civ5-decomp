// c5d-cflags: -/O2 -/Ob1 +/Od -/arch:SSE2 -/fp:fast

// src: GUESS (confidence: low)
struct Source_0080dbb0
{
    char m_pad00[0x20];
    unsigned int m_flags;        // +0x20
    float m_rate;                // +0x24
    int m_levelCount;            // +0x28
    unsigned int** m_levels;     // +0x2c
};

// src: GUESS (confidence: low)
struct State_0080dbb0
{
    unsigned int m_flag;         // +0x00
    Source_0080dbb0* m_source;   // +0x04
    float m_08;
    float m_0C;
    float m_10;
    float m_length;              // +0x14
    int m_18;
    int m_1C;
    float m_20;
    float m_24;
    float m_28;
    float m_remaining;           // +0x2c
    float m_invDuration;         // +0x30
};

// src: GUESS (confidence: low) [0x0080dbb0]
void InitState_0080dbb0(State_0080dbb0* s, Source_0080dbb0* src)
{
    s->m_flag = src->m_flags & 1;
    s->m_source = src;
    s->m_08 = 1.0f;
    s->m_0C = 1.0f;
    s->m_10 = 0.0f;
    s->m_length = (float)*s->m_source->m_levels[src->m_levelCount - 1];
    s->m_18 = 0;
    s->m_1C = 1;
    s->m_20 = 0.0f;
    s->m_24 = 0.0f;
    s->m_28 = 0.0f;
    s->m_remaining = s->m_length;
    s->m_invDuration = 1.0f / (s->m_remaining / src->m_rate);
}
