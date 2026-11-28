// c5d-cflags: -/GL
// c5d-pch: string
#include <string>

// src: GUESS (confidence: low)
inline void AssignOrClear_004afa90(std::string& str, const char* sz)
{
    if (sz)
        str.assign(sz);
    else
        str.clear();
}

// src: GUESS (confidence: low)
struct NamePair_004afa90 {
    char m_pad0[0x48];
    // src: GUESS (confidence: low)
    std::string m_strFirst;         // +0x48
    // src: GUESS (confidence: low)
    std::string m_strSecond;        // +0x64

    void SetNames(const char* szFirst, const char* szSecond);
};

// Copies both names; a null pointer clears that name.
// src: GUESS 0x004afa90 (confidence: low)
void NamePair_004afa90::SetNames(const char* szFirst, const char* szSecond)
{
    AssignOrClear_004afa90(m_strFirst, szFirst);
    AssignOrClear_004afa90(m_strSecond, szSecond);
}
