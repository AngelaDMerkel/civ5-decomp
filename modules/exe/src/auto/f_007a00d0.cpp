// src: GUESS (confidence: low)
struct WriteStream_007a00d0
{
    char* m_ptr;
    int m_04;
    unsigned int m_left;

    bool WriteU32(unsigned int v)
    {
        if (m_left < 4)
            return false;
        *(unsigned int*)m_ptr = v;
        m_left -= 4;
        m_ptr += 4;
        return true;
    }
};

// src: GUESS (confidence: low)
struct UIntArray_007a00d0
{
    unsigned int* m_data;
    unsigned int m_count;
};

// src: GUESS (confidence: medium) [0x007a00d0]
bool WriteUIntArray_007a00d0(const UIntArray_007a00d0& arr, WriteStream_007a00d0& s)
{
    unsigned int count = arr.m_count;
    if (s.WriteU32(count))
    {
        bool ok = true;
        for (unsigned int i = 0; i < count; ++i)
            ok &= s.WriteU32(arr.m_data[i]);
        return ok;
    }
    return false;
}
