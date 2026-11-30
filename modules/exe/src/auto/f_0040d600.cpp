// c5d-cflags: -/GL -/EHsc +/Oy-   (this area of the exe keeps frame pointers)
// c5d-pch: string
// Copy-constructs `count` strings from one value into uninitialized storage; returns the end.

#include <new>
#include <string>

// src: GUESS (confidence: medium) [0x0040d600]
std::string* __stdcall UninitializedFill_0040d600(std::string* first, unsigned int count, const std::string& value)
{
    unsigned int n = count;
    for (std::string* p = first; n > 0; --n, ++p)
        new (p) std::string(value);
    return first + count;
}
