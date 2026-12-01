// src: GUESS (confidence: low) [0x00b41a84]
extern int g_byteOrder_00cb0ae4;

// 1 for little-endian, 2 for big-endian, detected on first use.
// src: GUESS (confidence: low)
inline int GetByteOrder_00478f20()
{
    if (g_byteOrder_00cb0ae4 == 0)
    {
        union
        {
            int value;
            unsigned char bytes[4];
        } probe;
        probe.bytes[0] = 1;
        probe.bytes[1] = 0;
        probe.bytes[2] = 0;
        probe.bytes[3] = 0;
        g_byteOrder_00cb0ae4 = (probe.value == 1) ? 1 : 2;
    }
    return g_byteOrder_00cb0ae4;
}

// src: GUESS (confidence: low)
class Stream_00478f20
{
public:
    virtual void v00();
    virtual void v01();
    // src: GUESS (confidence: low)
    virtual void Write(int size, const void* data);

    // src: GUESS (confidence: low) [0x00478f20]
    void WriteU32(const unsigned int* value);

    int m_04;
    int m_byteOrder; // +0x08
};

void Stream_00478f20::WriteU32(const unsigned int* value)
{
    int order = m_byteOrder;
    if (order != GetByteOrder_00478f20())
    {
        unsigned int tmp = *value;
        if (GetByteOrder_00478f20() != order)
        {
            unsigned char* b = (unsigned char*)&tmp;
            unsigned char t = b[0];
            b[0] = b[3];
            b[3] = t;
            t = b[1];
            b[1] = b[2];
            b[2] = t;
        }
        Write(4, &tmp);
    }
    else
    {
        Write(4, value);
    }
}
