// c5d-cflags: -/EHsc -/GL
// c5d-pch: string
#include <string>

// Hash traits for the string-keyed hash maps: FNV-1 over a sample of about
// ten characters spread across the string.
// src: GUESS (confidence: medium)
struct StringHash_10002420 {
    // src: GUESS 0x10002420 (confidence: medium)
    size_t operator()(const std::string& key) const;
};

size_t StringHash_10002420::operator()(const std::string& key) const
{
    size_t hash = 2166136261U;
    size_t i = 0;
    size_t len = key.size();
    size_t stride = len / 10 + 1;
    if (stride < len) {
        len -= stride;
    }
    for (; i < len; i += stride) {
        hash = 16777619U * hash ^ (size_t)key[i];
    }
    return hash;
}
