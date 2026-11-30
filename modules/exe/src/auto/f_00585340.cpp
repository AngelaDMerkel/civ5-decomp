// Copies a range of 0xa0-byte records backward (the overlapping-safe direction), as
// std::copy_backward does; returns the new start of the destination.

// src: GUESS (confidence: low)
struct Record_00585340
{
    int m_data[0x28];
};

// src: GUESS (confidence: medium) [0x00585340]
Record_00585340* CopyBackward_00585340(Record_00585340* first, Record_00585340* last, Record_00585340* dest)
{
    while (first != last)
        *--dest = *--last;
    return dest;
}
