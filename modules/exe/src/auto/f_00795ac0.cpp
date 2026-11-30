#include <string.h>
#include <algorithm>

// src: GUESS (confidence: low)
struct NamedText_00795ac0
{
    NamedText_00795ac0& operator=(const NamedText_00795ac0& o)
    {
        m_iValue = o.m_iValue;
        strcpy_s(m_szName, sizeof(m_szName), o.m_szName);
        strcpy_s(m_szText, sizeof(m_szText), o.m_szText);
        return *this;
    }

    char m_szName[0x40];
    char m_szText[0x200];
    int m_iValue;
};

// src: GUESS (confidence: low) [0x00795ac0]
void __cdecl Fill_00795ac0(NamedText_00795ac0* first, NamedText_00795ac0* last, const NamedText_00795ac0& value)
{
    std::fill(first, last, value);
}
