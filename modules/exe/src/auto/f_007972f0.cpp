// c5d-cflags: -/arch:SSE2 +/arch:SSE
#include <string.h>
#include <algorithm>

// src: GUESS (confidence: low)
struct Header16_007972f0
{
    int m_a;
    int m_b;
    int m_c;
    int m_d;
};

// src: GUESS (confidence: low)
struct TextEntry_007972f0
{
    Header16_007972f0 m_header;
    char m_text[0x200];
    int m_value;

    TextEntry_007972f0& operator=(const TextEntry_007972f0& o)
    {
        m_value = o.m_value;
        m_header = o.m_header;
        strcpy_s(m_text, 0x200, o.m_text);
        return *this;
    }
};

// src: GUESS (confidence: low)
void ForceFill_007972f0(TextEntry_007972f0* first, TextEntry_007972f0* last, const TextEntry_007972f0& val)
{
    std::fill(first, last, val);
}
