// c5d-cflags: -/EHsc
#include <string>

// src: GUESS (confidence: low)
struct StringSet6_004b1a40
{
    std::string m_00;
    std::string m_1C;
    std::string m_38;
    std::string m_54;
    std::string m_70;
    std::string m_8C;
};

// Emits StringSet6_004b1a40's implicit copy constructor out of line.
// src: GUESS (confidence: low)
StringSet6_004b1a40* CopyStringSet6_004b1a40(const StringSet6_004b1a40& other)
{
    return new StringSet6_004b1a40(other);
}
