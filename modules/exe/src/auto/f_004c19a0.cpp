#include <map>
#include <string.h>

// src: GUESS (confidence: low)
struct PooledStringLess_004c19a0 {
    // src: GUESS (confidence: low)
    const char** m_ppPool;

    bool operator()(int iLeft, int iRight) const
    {
        return strcmp(*m_ppPool + iLeft, *m_ppPool + iRight) < 0;
    }
};

// src: LIB [0x004c19a0]
typedef std::map<int, int, PooledStringLess_004c19a0> PooledStringSet_004c19a0;

// src: GUESS (confidence: low)
PooledStringSet_004c19a0::const_iterator ForceLowerBound_004c19a0(const PooledStringSet_004c19a0& s, const int& iKey)
{
    return s.lower_bound(iKey);
}
