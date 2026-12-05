// c5d-cflags: -/GL
// c5d-pch: string
#include <string>
#include <string.h>

// src: GUESS (confidence: low) [0x007d34a0]
class NamedEntry_007d34a0
{
public:
    // src: GUESS (confidence: low) [0x007d34a0]
    bool NameDiffers(const std::string& name) const;

    const char* m_name;
};

bool NamedEntry_007d34a0::NameDiffers(const std::string& name) const
{
    return strcmp(m_name, name.c_str()) != 0;
}
