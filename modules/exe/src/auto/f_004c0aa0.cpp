#include <string.h>

// Orders strings stored as offsets into a shared text pool.
// src: GUESS (confidence: low)
struct PoolStringLess_004c0aa0 {
    // src: GUESS 0x004c0aa0 (confidence: medium)
    bool operator()(int iLeft, int iRight) const;

    // src: GUESS (confidence: medium)
    const char** m_ppPool;   // +0
};

bool PoolStringLess_004c0aa0::operator()(int iLeft, int iRight) const
{
    const char* pPool = *m_ppPool;
    return strcmp(pPool + iLeft, pPool + iRight) < 0;
}
