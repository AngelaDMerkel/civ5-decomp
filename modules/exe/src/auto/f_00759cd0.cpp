#include <string.h>
#include <algorithm>

// src: GUESS (confidence: low)
class ByteBuffer_00759cd0
{
public:
    // src: GUESS (confidence: low) [0x00759cd0]
    ByteBuffer_00759cd0& operator=(const ByteBuffer_00759cd0& o);

    unsigned char m_aData[0x400];
    unsigned int m_uSize;
};

ByteBuffer_00759cd0& ByteBuffer_00759cd0::operator=(const ByteBuffer_00759cd0& o)
{
    m_uSize = 0;
    unsigned int size = o.m_uSize;
    unsigned int capacity = sizeof(m_aData);
    unsigned int n = std::min(size, capacity);
    memmove_s(m_aData, sizeof(m_aData), o.m_aData, n);
    m_uSize = n;
    return *this;
}
