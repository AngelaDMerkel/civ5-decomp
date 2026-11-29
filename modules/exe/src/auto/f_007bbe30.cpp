#include <string.h>

// src: GUESS (confidence: low)
class Surface_007bbe30
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    // src: GUESS (confidence: low)
    virtual int CopyPixels();

    // src: GUESS (confidence: low)
    int m_id;
    // src: GUESS (confidence: low)
    int m_rowBytes;
    // src: GUESS (confidence: low)
    int m_rows;
    char m_pad[0x10];
    // src: GUESS (confidence: low)
    const void* m_source;
    // src: GUESS (confidence: low)
    int m_copied;
    // src: GUESS (confidence: low)
    char m_pixels[1];
};

// src: GUESS (confidence: low) [0x007bbe30]
int Surface_007bbe30::CopyPixels()
{
    m_copied = 1;
    memcpy(m_pixels, m_source, m_rows * m_rowBytes);
    return m_id;
}
