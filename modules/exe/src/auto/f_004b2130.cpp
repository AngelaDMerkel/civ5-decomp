// c5d-cflags: -/GL -/EHsc
// c5d-pch: string
#include <new>
#include <string>

// src: GUESS (confidence: low)
struct StringRecord_004b2130 {
    std::string m_00;
    std::string m_1c;
    std::string m_38;
    std::string m_54;
    std::string m_70;
    std::string m_8c;
};

// src: GUESS (confidence: low) [0x004b2130]
void ConstructRecords_004b2130(StringRecord_004b2130* first, unsigned int count, const StringRecord_004b2130& value)
{
    for (; count > 0; --count, ++first)
        new (first) StringRecord_004b2130(value);
}
