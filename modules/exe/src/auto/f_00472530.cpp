#include <list>
#include <string.h>

// A named entry in the owner's list.
// src: GUESS (confidence: low)
struct NamedEntry_00472530 {
    int m_field00;
    // src: GUESS (confidence: medium)
    const char* m_szName;   // +0x04
};

// src: GUESS (confidence: low)
class Unk_00472530 {
public:
    // The entry whose name matches szName (case-insensitive), or 0.
    // src: GUESS 0x00472530 (confidence: medium)
    NamedEntry_00472530* FindEntry(const char* szName);

private:
    char m_pad000[0x1c8];
    // src: GUESS (confidence: medium)
    std::list<NamedEntry_00472530> m_kEntries;   // +0x1c8
};

NamedEntry_00472530* Unk_00472530::FindEntry(const char* szName)
{
    if (szName != 0) {
        for (std::list<NamedEntry_00472530>::iterator it = m_kEntries.begin(); it != m_kEntries.end(); ++it) {
            if (_stricmp(it->m_szName, szName) == 0) {
                return &*it;
            }
        }
    }
    return 0;
}
