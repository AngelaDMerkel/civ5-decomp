// src: GUESS (confidence: low)
struct ByteReader_0079d760 {
    // src: GUESS (confidence: low)
    const unsigned char* m_pData;   // +0x0
    // src: GUESS (confidence: low)
    unsigned int m_uiRemaining;     // +0x4

    bool Read(int& iValue)
    {
        if (m_uiRemaining < 4)
        {
            m_uiRemaining = 0;
            return false;
        }
        iValue = *(const int*)m_pData;
        m_uiRemaining -= 4;
        m_pData += 4;
        return true;
    }
};

// src: GUESS (confidence: low)
class MessageTarget_0079d760 {
public:
    typedef void (MessageTarget_0079d760::*Handler2)(int iA, int iB);

    void Dispatch2(Handler2 pfnHandler, ByteReader_0079d760& kReader);
};

// src: GUESS (confidence: low) [0x0079d760]
void MessageTarget_0079d760::Dispatch2(Handler2 pfnHandler, ByteReader_0079d760& kReader)
{
    int iA;
    int iB;
    bool bA = kReader.Read(iA);
    bool bB = kReader.Read(iB);
    if (bA & bB)
        (this->*pfnHandler)(iA, iB);
}
