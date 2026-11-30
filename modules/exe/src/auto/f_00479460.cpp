// Writes an 8-byte value to the stream, after which the byte order is detected (once).

// src: GUESS (confidence: low) [0x00b41a84]
extern int g_byteOrder_00cb0ae4;

// 1 for little-endian, 2 for big-endian, detected on first use.
// src: GUESS (confidence: low)
inline int GetByteOrder_00479460()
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
class Stream_00479460
{
public:
    virtual void v00();
    // src: GUESS (confidence: low)
    virtual void Write(int size, const void* data);

    // src: GUESS (confidence: low) [0x00479460]
    void Write64(const void* data);
};

void Stream_00479460::Write64(const void* data)
{
    Write(8, data);
    GetByteOrder_00479460();
}
