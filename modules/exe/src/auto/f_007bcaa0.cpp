#include <string.h>
#include <string>

// src: GUESS (confidence: low)
class UnkNamed_007bcaa0
{
public:
    // src: GUESS (confidence: medium) [0x007bcaa0]
    void SetName(const char* name);

    char m_pad0[0x64];
    // src: GUESS (confidence: low)
    int m_dirty;
    char m_pad68[0x90 - 0x68];
    // src: GUESS (confidence: low)
    std::string m_name;
};

void UnkNamed_007bcaa0::SetName(const char* name)
{
    if (name && strcmp(m_name.c_str(), name) != 0)
    {
        m_name.assign(name);
        m_dirty = 1;
    }
}
