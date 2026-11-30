#include <string.h>

// src: GUESS (confidence: low)
struct ByteReader_007ab1b0 {
    // src: GUESS (confidence: low)
    const unsigned char* m_pData;   // +0x0
    // src: GUESS (confidence: low)
    unsigned int m_uiRemaining;     // +0x4

    template <class T>
    bool Read(T& kValue)
    {
        if (m_uiRemaining < 4)
        {
            m_uiRemaining = 0;
            return false;
        }
        memcpy(&kValue, m_pData, 4);
        m_uiRemaining -= 4;
        m_pData += 4;
        return true;
    }
};

// src: GUESS (confidence: low)
class MessageTarget_007ab1b0 {
public:
    typedef void (MessageTarget_007ab1b0::*Handler2)(int iA, float fB);

    void Dispatch2(Handler2 pfnHandler, ByteReader_007ab1b0& kReader);
};

// src: GUESS (confidence: low) [0x007ab1b0]
void MessageTarget_007ab1b0::Dispatch2(Handler2 pfnHandler, ByteReader_007ab1b0& kReader)
{
    int iA;
    float fB;
    bool bA = kReader.Read(iA);
    bool bB = kReader.Read(fB);
    if (bA & bB)
        (this->*pfnHandler)(iA, fB);
}
