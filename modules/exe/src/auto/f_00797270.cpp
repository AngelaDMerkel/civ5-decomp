// c5d-cflags: -/arch:SSE2
#include <string.h>

// src: GUESS (confidence: low)
struct Header_00797270 {
    int m_a;
    int m_b;
    int m_c;
    int m_d;
};

// src: GUESS (confidence: low)
struct TextRecord_00797270 {
    TextRecord_00797270& operator=(const TextRecord_00797270& other)
    {
        m_iValue = other.m_iValue;
        m_header = other.m_header;
        strcpy_s(m_szText, sizeof(m_szText), other.m_szText);
        return *this;
    }

    Header_00797270 m_header;   // +0x000
    char m_szText[0x200];       // +0x010
    int m_iValue;               // +0x210
};

// src: GUESS (confidence: low) [0x00797270]
TextRecord_00797270* CopyRecords_00797270(TextRecord_00797270* first, TextRecord_00797270* last,
                                          TextRecord_00797270* dest)
{
    for (; first != last; ++dest, ++first)
        *dest = *first;
    return dest;
}
