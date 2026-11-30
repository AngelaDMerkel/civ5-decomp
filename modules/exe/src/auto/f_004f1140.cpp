#include <set>
#include <string.h>

// src: GUESS (confidence: low)
struct CaseInsensitiveLess_004f1140 {
    bool operator()(const char* szLeft, const char* szRight) const
    {
        return _stricmp(szLeft, szRight) < 0;
    }
};

// src: LIB [0x004f1140]
typedef std::set<const char*, CaseInsensitiveLess_004f1140> NameSet_004f1140;

// src: GUESS (confidence: low)
NameSet_004f1140::const_iterator ForceLowerBound_004f1140(const NameSet_004f1140& s, const char* const& szKey)
{
    return s.lower_bound(szKey);
}
