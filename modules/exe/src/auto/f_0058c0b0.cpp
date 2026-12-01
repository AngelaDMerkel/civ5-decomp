#include <map>
#include <string.h>

// src: GUESS (confidence: low)
struct StrLess_0058c0b0
{
    bool operator()(const char* a, const char* b) const { return strcmp(a, b) < 0; }
};

// src: LIB [0x0058c0b0]
typedef std::map<const char*, int, StrLess_0058c0b0> StrMap_0058c0b0;

// src: GUESS (confidence: low)
StrMap_0058c0b0::const_iterator ForceLowerBound_0058c0b0(const StrMap_0058c0b0& m, const char* const& key)
{
    return m.lower_bound(key);
}
