// c5d-cflags: -/GL -/EHsc
// c5d-pch: string
// Copy-constructs a range of (id, name) pairs into uninitialized storage; returns the end.

#include <new>
#include <string>

// src: GUESS (confidence: low)
struct NamedId_004adbf0
{
    int m_id;
    std::string m_name;
};

// src: GUESS (confidence: medium) [0x004adbf0]
NamedId_004adbf0* UninitializedCopy_004adbf0(const NamedId_004adbf0* first, const NamedId_004adbf0* last, NamedId_004adbf0* dest)
{
    for (; first != last; ++first, ++dest)
        new (dest) NamedId_004adbf0(*first);
    return dest;
}
