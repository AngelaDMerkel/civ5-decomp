// Fills a run of uninitialized 0x48-byte records with copies of one value; returns
// the end of the run.

#include <new>

// src: GUESS (confidence: low)
struct Record_00782f90
{
    int m_data[0x12];
};

// src: GUESS (confidence: medium) [0x00782f90]
Record_00782f90* __stdcall UninitializedFill_00782f90(Record_00782f90* first, unsigned int count, const Record_00782f90& value)
{
    Record_00782f90* p = first;
    for (unsigned int n = count; n > 0; --n, ++p)
        new (p) Record_00782f90(value);
    return first + count;
}
