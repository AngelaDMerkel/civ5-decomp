// c5d-cflags: -/EHsc -/arch:SSE2 +/arch:SSE
#include <string.h>
#include <memory>

// src: GUESS (confidence: low)
struct NamedEntry214_007977e0
{
    NamedEntry214_007977e0(const NamedEntry214_007977e0& other)
    {
        m_210 = other.m_210;
        m_header = other.m_header;
        strcpy_s(m_name, sizeof(m_name), other.m_name);
    }

    // src: GUESS (confidence: low)
    struct Header
    {
        int m_00;
        int m_04;
        int m_08;
        int m_0C;
    } m_header;
    // src: GUESS (confidence: low)
    char m_name[0x200];
    int m_210;
};

// std::uninitialized_fill_n for these entries, emitted on its own.
template void std::_Uninit_fill_n<NamedEntry214_007977e0*, unsigned int, NamedEntry214_007977e0,
    std::allocator<NamedEntry214_007977e0> >(
    NamedEntry214_007977e0*, unsigned int, const NamedEntry214_007977e0&,
    std::allocator<NamedEntry214_007977e0>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
