// c5d-cflags: -/GL
// c5d-pch: string
#include <string>
#include <string.h>

// src: GUESS (confidence: low) [0x007d3450]
class NamedEntry_007d3450
{
public:
    // src: GUESS (confidence: low) [0x007d3450]
    bool NameEquals(const std::string& name) const;

    const char* m_name;
};

bool NamedEntry_007d3450::NameEquals(const std::string& name) const
{
    return strcmp(m_name, name.c_str()) == 0;
}
