// Copies a range of 0x104-byte records backward (the overlapping-safe direction), as
// std::copy_backward does; returns the new start of the destination.

// src: GUESS (confidence: low)
struct Record_007aed80
{
    int m_data[0x41];
};

// src: GUESS (confidence: medium) [0x007aed80]
Record_007aed80* CopyBackward_007aed80(Record_007aed80* first, Record_007aed80* last, Record_007aed80* dest)
{
    while (first != last)
        *--dest = *--last;
    return dest;
}
