#include <string.h>

// src: GUESS (confidence: low)
struct NamedEntry_008497f0 {
    int m_id;
    char m_text[0x80];
    char m_name[0x80];
    int m_104;

    NamedEntry_008497f0(int id, const char* name);
};

// src: GUESS (confidence: low) [0x008497f0]
NamedEntry_008497f0::NamedEntry_008497f0(int id, const char* name)
{
    m_id = id;
    m_104 = 0;
    if (name != 0 && strlen(name) < sizeof(m_name))
        strcpy(m_name, name);
    else
        m_name[0] = '\0';
    m_text[0] = '\0';
}
