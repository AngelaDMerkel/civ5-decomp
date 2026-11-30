#include <string>

// src: GUESS (confidence: low)
struct TextSet_004b20d0
{
    std::string m_s00;
    std::string m_s1c;
    std::string m_s38;
    std::string m_s54;
    std::string m_s70;
    std::string m_s8c;
};

// src: GUESS (confidence: low) [0x004b20d0]
void __cdecl DestroyRange_004b20d0(TextSet_004b20d0* first, TextSet_004b20d0* last)
{
    for (; first != last; ++first) {
        first->m_s8c.~basic_string();
        first->m_s70.~basic_string();
        first->m_s54.~basic_string();
        first->m_s38.~basic_string();
        first->m_s1c.~basic_string();
        first->m_s00.~basic_string();
    }
}
