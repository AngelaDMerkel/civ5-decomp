#include <string.h>

// src: GUESS (confidence: low)
struct NamedEntry_005608f0
{
    char m_name[0x4c];
};

// src: GUESS (confidence: low)
struct NameRef_005608f0
{
    const char* m_str;
};

// src: GUESS (confidence: low)
class NameTable_005608f0
{
public:
    // src: GUESS (confidence: medium) [0x005608f0]
    unsigned int FindIndex(const NameRef_005608f0& name);

    char m_pad[0x40c20];
    NamedEntry_005608f0* m_entries; // +0x40c20
    unsigned int m_count;           // +0x40c24
};

unsigned int NameTable_005608f0::FindIndex(const NameRef_005608f0& name)
{
    for (unsigned int i = 0; i < m_count; ++i)
    {
        if (strcmp(name.m_str, m_entries[i].m_name) == 0)
            return i;
    }
    return 0;
}
