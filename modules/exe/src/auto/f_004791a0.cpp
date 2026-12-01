// src: GUESS (confidence: low) [0x00b41a84]
extern int g_byteOrder_00cb0ae4;

// 1 for little-endian, 2 for big-endian, detected on first use.
// src: GUESS (confidence: low)
inline int GetByteOrder_004791a0()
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
class Stream_004791a0
{
public:
    virtual void v00();
    virtual void v01();
    // src: GUESS (confidence: low)
    virtual void Write(int size, const void* data);

    // src: GUESS (confidence: low) [0x004791a0]
    void WriteU16(const unsigned short* value);

    int m_04;
    int m_byteOrder; // +0x08
};

void Stream_004791a0::WriteU16(const unsigned short* value)
{
    int order = m_byteOrder;
    if (order != GetByteOrder_004791a0())
    {
        unsigned short tmp = *value;
        if (GetByteOrder_004791a0() != order)
        {
            unsigned char* b = (unsigned char*)&tmp;
            unsigned char t = b[0];
            b[0] = b[1];
            b[1] = t;
        }
        Write(2, &tmp);
    }
    else
    {
        Write(2, value);
    }
}
