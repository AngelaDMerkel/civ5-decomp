#include <stdlib.h>

// src: GUESS (confidence: low)
class HashIndex_004562f0
{
public:
    // src: GUESS (confidence: low) [0x004562f0]
    unsigned int GetBucket(const unsigned int& key) const;

    char m_pad00[0x20];
    unsigned int m_uMask;
    unsigned int m_uBuckets;
};

unsigned int HashIndex_004562f0::GetBucket(const unsigned int& key) const
{
    ldiv_t d = ldiv((key ^ 0xdeadbeef) & 0x7fffffff, 127773);
    long h = 16807 * d.rem - 2836 * d.quot;
    if (h < 0)
        h += 0x7fffffff;
    unsigned int b = h & m_uMask;
    if (m_uBuckets <= b)
        b = b - (m_uMask >> 1) - 1;
    return b;
}
