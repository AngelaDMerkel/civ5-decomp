#include <string>

// src: GUESS (confidence: medium)
struct Stream_0082bde0
{
    // src: GUESS (confidence: low) [0x00478e80]
    void Read(void* out);
    // src: GUESS (confidence: medium) [0x0082bde0]
    void ReadInt(int* out);
    // src: GUESS (confidence: low) [0x00479460]
    void Read64(void* out);
};

// src: GUESS (confidence: low) [0x007d3560]
struct NetAddress_007d3560
{
    int m_type;
    int m_port;
    unsigned __int64 m_id;
    std::string m_host;
};

// src: GUESS (confidence: low) [0x004896e0]
void ReadString_004896e0(Stream_0082bde0& stream, std::string& out);

// src: GUESS (confidence: low) [0x007d3560]
Stream_0082bde0& operator>>(Stream_0082bde0& stream, NetAddress_007d3560& addr)
{
    unsigned char type;
    stream.Read(&type);
    addr.m_type = type;
    stream.ReadInt(&addr.m_port);
    if (addr.m_type == 2)
    {
        unsigned __int64 id;
        stream.Read64(&id);
        addr.m_id = id;
    }
    else
    {
        ReadString_004896e0(stream, addr.m_host);
    }
    return stream;
}
