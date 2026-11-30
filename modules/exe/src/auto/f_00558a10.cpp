#include <string.h>
#include <vector>

// src: GUESS (confidence: low)
struct Entry64_00558a10 {
    unsigned char m_data[64];
};

// src: GUESS (confidence: low)
struct EntryOwner_00558a10 {
    unsigned char m_pad0[0x15f8];
    // src: GUESS (confidence: low)
    std::vector<Entry64_00558a10>* m_pEntries;  // +0x15f8
};

// src: GUESS (confidence: low)
struct NamedItem_00558a10 {
    // src: GUESS (confidence: low)
    const char* m_szName;
};

// src: GUESS (confidence: low)
extern const char* g_aszCategoryTags_00558a10[4];

// src: GUESS (confidence: low)
struct KeyBuilder_00558a10 {
    unsigned char m_pad0[0x15dc];
    // src: GUESS (confidence: low)
    int m_iPartA;  // +0x15dc
    // src: GUESS (confidence: low)
    int m_iPartB;  // +0x15e0

    int BuildKey(const EntryOwner_00558a10& kOwner, const NamedItem_00558a10& kItem, int iUnused0, int iUnused1);
};

// src: GUESS (confidence: low) [0x00558a10]
int KeyBuilder_00558a10::BuildKey(const EntryOwner_00558a10& kOwner, const NamedItem_00558a10& kItem, int iUnused0, int iUnused1)
{
    int iCategory = 0;
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (strstr(kItem.m_szName, g_aszCategoryTags_00558a10[i]) != 0)
            break;
        ++iCategory;
    }
    int iLast = (int)kOwner.m_pEntries->size() - 1;
    return (((((iCategory << 8) | m_iPartA) << 8) | m_iPartB) << 8) | iLast;
}
