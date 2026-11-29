#include <string.h>

// Orders C strings by strcmp (a map/set comparator).
// src: GUESS (confidence: medium)
struct StringLess_004218a0 {
    // src: GUESS 0x004218a0 (confidence: medium)
    bool operator()(const char* const& szLeft, const char* const& szRight) const;
};

bool StringLess_004218a0::operator()(const char* const& szLeft, const char* const& szRight) const
{
    return strcmp(szLeft, szRight) < 0;
}
