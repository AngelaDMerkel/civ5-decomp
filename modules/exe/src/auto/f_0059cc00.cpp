#include <stdlib.h>

// src: GUESS (confidence: low)
struct HashKey_0059cc00
{
    int m_iId;
    unsigned int m_uHash;
};

// src: GUESS (confidence: low)
class HashIndex_0059cc00
{
public:
    // src: GUESS (confidence: low) [0x0059cc00]
    unsigned int GetBucket(const HashKey_0059cc00& key) const;

    char m_pad00[0x20];
    unsigned int m_uMask;
    unsigned int m_uBuckets;
};

unsigned int HashIndex_0059cc00::GetBucket(const HashKey_0059cc00& key) const
{
    ldiv_t d = ldiv((key.m_uHash ^ 0xdeadbeef) & 0x7fffffff, 127773);
    long h = 16807 * d.rem - 2836 * d.quot;
    if (h < 0)
        h += 0x7fffffff;
    unsigned int b = h & m_uMask;
    if (m_uBuckets <= b)
        b = b - (m_uMask >> 1) - 1;
    return b;
}
