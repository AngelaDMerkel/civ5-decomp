#include <string.h>
#include <algorithm>

// src: GUESS (confidence: low)
struct TextEntry_00795a50
{
    char m_name[0x40];
    char m_text[0x200];
    int m_value;

    TextEntry_00795a50& operator=(const TextEntry_00795a50& o)
    {
        m_value = o.m_value;
        strcpy_s(m_name, 0x40, o.m_name);
        strcpy_s(m_text, 0x200, o.m_text);
        return *this;
    }
};

// src: GUESS (confidence: low)
TextEntry_00795a50* ForceCopy_00795a50(TextEntry_00795a50* first, TextEntry_00795a50* last, TextEntry_00795a50* dest)
{
    return std::copy(first, last, dest);
}
