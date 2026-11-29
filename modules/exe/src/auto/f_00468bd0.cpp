#include <string.h>

// An 8-byte entry whose reset state is { 0, 3 }.
// src: GUESS (confidence: low)
struct Entry_00468bd0 {
    int m_value;   // +0
    int m_state;   // +4
};

// Resets iCount entries: zero-fills them when bZero, else sets each to { 0, 3 }.
// src: GUESS 0x00468bd0 (confidence: low)
void ResetEntries_00468bd0(Entry_00468bd0* pEntries, unsigned int uiCount, bool bZero)
{
    if (bZero) {
        memset(pEntries, 0, uiCount * sizeof(Entry_00468bd0));
        return;
    }
    for (unsigned int i = 0; i < uiCount; ++i) {
        pEntries->m_value = 0;
        pEntries->m_state = 3;
        ++pEntries;
    }
}
