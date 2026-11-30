// Copies a range of 28-byte records forward; returns the end of the destination.

// src: GUESS (confidence: low)
struct Record_0086c8e0
{
    int m_data[7];
};

// src: GUESS (confidence: medium) [0x0086c8e0]
Record_0086c8e0* Copy_0086c8e0(const Record_0086c8e0* first, const Record_0086c8e0* last, Record_0086c8e0* dest)
{
    for (; first != last; ++first, ++dest)
        *dest = *first;
    return dest;
}
