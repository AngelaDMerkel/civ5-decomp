#include <string.h>

// src: GUESS (confidence: low) [0x00968e38]
extern const char g_szPrefixA_00968e38[];
// src: GUESS (confidence: low) [0x00968e40]
extern const char g_szPrefixB_00968e40[];

// src: GUESS (confidence: low) [0x00625d50]
bool HasKnownPrefix_00625d50(const char* name)
{
    if (name == 0 || strlen(name) < 5)
        return false;
    if (_strnicmp(g_szPrefixA_00968e38, name, 5) == 0)
        return true;
    bool bMatch = _strnicmp(g_szPrefixB_00968e40, name, 5) == 0;
    return bMatch;
}
