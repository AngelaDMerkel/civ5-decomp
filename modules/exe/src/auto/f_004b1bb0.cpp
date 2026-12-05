// c5d-cflags: -/GL
// c5d-pch: string
#include <string>

// src: GUESS (confidence: low)
struct StringRecord_004b1bb0 {
    std::string m_00;
    std::string m_1c;
    std::string m_38;
    std::string m_54;
    std::string m_70;
    std::string m_8c;
};

// src: GUESS (confidence: low) [0x004b1bb0]
void FillRecords_004b1bb0(StringRecord_004b1bb0* first, StringRecord_004b1bb0* last, const StringRecord_004b1bb0& value)
{
    for (; first != last; ++first)
        *first = value;
}
