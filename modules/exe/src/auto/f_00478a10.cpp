// src: GUESS (confidence: low)
template <class T>
inline void SwapIfDistinct_00478a10(T& a, T& b)
{
    if (&a != &b)
    {
        T t = a;
        a = b;
        b = t;
    }
}

// src: GUESS (confidence: low) [0x00b41a84]
extern int g_byteOrder_00cb0ae4;

// 1 for little-endian, 2 for big-endian, detected on first use.
// src: GUESS (confidence: low)
inline int GetByteOrder_00478a10()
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

// src: GUESS (confidence: medium) [0x00478a10]
void SwapBytes32_00478a10(void* data, int byteOrder)
{
    if (GetByteOrder_00478a10() != byteOrder)
    {
        unsigned char* p = (unsigned char*)data;
        SwapIfDistinct_00478a10(p[0], p[3]);
        SwapIfDistinct_00478a10(p[1], p[2]);
    }
}
