// Writes a 2-byte value to the stream, swapping it if the stream's byte order differs.

// src: GUESS (confidence: low) [0x00b41a84]
extern int g_byteOrder_00cb0ae4;

// 1 for little-endian, 2 for big-endian, detected on first use.
// src: GUESS (confidence: low)
inline int GetByteOrder_00479570()
{
    if (g_byteOrder_00cb0ae4 == 0)
    {
        union
        {
            int value;
            unsigned char bytes[4];
        } probe;
        probe.bytes[1] = 0;
        probe.bytes[2] = 0;
        probe.bytes[3] = 0;
        probe.bytes[0] = 1;
        g_byteOrder_00cb0ae4 = (probe.value == 1) ? 1 : 2;
    }
    return g_byteOrder_00cb0ae4;
}

// src: GUESS (confidence: low)
template <class T>
inline void SwapIfDistinct_00479570(T& a, T& b)
{
    if (&a != &b)
    {
        T t = a;
        a = b;
        b = t;
    }
}

// src: GUESS (confidence: low)
class Stream_00479570
{
public:
    virtual void v00();
    // src: GUESS (confidence: low)
    virtual void Write(int size, const void* data);

    // src: GUESS (confidence: low) [0x00479570]
    void Write16(void* data);

    int m_04;
    // src: GUESS (confidence: low)
    int m_byteOrder;
};

void Stream_00479570::Write16(void* data)
{
    Write(2, data);
    int order = m_byteOrder;
    if (GetByteOrder_00479570() != order)
    {
        unsigned char* p = (unsigned char*)data;
        SwapIfDistinct_00479570(p[0], p[1]);
    }
}
