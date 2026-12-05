// c5d-cflags: -/arch:SSE2
#include <memory>
#include <string.h>

// src: GUESS (confidence: low)
struct Header_00795c70 {
    int m_a;
    int m_b;
    int m_c;
    int m_d;
};

// src: GUESS (confidence: low)
struct TextRecord_00795c70 {
    TextRecord_00795c70(const TextRecord_00795c70& other)
    {
        m_iValue = other.m_iValue;
        m_header = other.m_header;
        strcpy_s(m_szText, sizeof(m_szText), other.m_szText);
    }

    Header_00795c70 m_header;   // +0x000
    char m_szText[0x200];       // +0x010
    int m_iValue;               // +0x210
};

// src: LIB 0x00795c70
template TextRecord_00795c70* std::_Uninit_copy<TextRecord_00795c70*, TextRecord_00795c70*,
    std::allocator<TextRecord_00795c70> >(TextRecord_00795c70*, TextRecord_00795c70*,
    TextRecord_00795c70*, std::allocator<TextRecord_00795c70>&, std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag);
