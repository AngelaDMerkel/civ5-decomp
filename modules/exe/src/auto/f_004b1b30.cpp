// c5d-cflags: -/GL
// c5d-pch: string
#include <string>

// src: GUESS (confidence: low)
struct StringRecord_004b1b30 {
    std::string m_00;
    std::string m_1c;
    std::string m_38;
    std::string m_54;
    std::string m_70;
    std::string m_8c;
};

// src: GUESS (confidence: low) [0x004b1b30]
StringRecord_004b1b30* CopyRecordsBackward_004b1b30(StringRecord_004b1b30* first, StringRecord_004b1b30* last,
                                                    StringRecord_004b1b30* dest)
{
    while (first != last)
        *--dest = *--last;
    return dest;
}
