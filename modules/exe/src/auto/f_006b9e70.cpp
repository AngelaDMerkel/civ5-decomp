// Copies a range of 24-byte records forward; returns the end of the destination.

// src: GUESS (confidence: low)
struct Record_006b9e70
{
    Record_006b9e70& operator=(const Record_006b9e70& other)
    {
        m_a = other.m_a;
        m_b = other.m_b;
        m_c = other.m_c;
        m_d = other.m_d;
        m_e = other.m_e;
        m_f = other.m_f;
        return *this;
    }

    int m_a;
    int m_b;
    int m_c;
    int m_d;
    int m_e;
    int m_f;
};

// src: GUESS (confidence: medium) [0x006b9e70]
Record_006b9e70* Copy_006b9e70(const Record_006b9e70* first, const Record_006b9e70* last, Record_006b9e70* dest)
{
    for (; first != last; ++first, ++dest)
        *dest = *first;
    return dest;
}
