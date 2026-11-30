// Fills a run of uninitialized 12-byte records with copies of one value; returns the end.

#include <new>

// src: GUESS (confidence: low)
struct Record_006198f0
{
    Record_006198f0(const Record_006198f0& other) : m_a(other.m_a), m_b(other.m_b), m_c(other.m_c) {}

    int m_a;
    int m_b;
    int m_c;
};

// src: GUESS (confidence: medium) [0x006198f0]
Record_006198f0* __stdcall UninitializedFill_006198f0(Record_006198f0* first, unsigned int count, const Record_006198f0& value)
{
    unsigned int n = count;
    for (Record_006198f0* p = first; n > 0; --n, ++p)
        new (p) Record_006198f0(value);
    return first + count;
}
