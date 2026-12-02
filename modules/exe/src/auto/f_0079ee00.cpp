#include <string.h>

// src: EXE [0x00a13f97]
extern "C" char aDefault_009dea08[];

// src: GUESS (confidence: low)
struct MessageReader_0079ee00
{
    // src: GUESS (confidence: medium)
    const char* m_pCursor;
    // src: GUESS (confidence: medium)
    unsigned int m_uiRemaining;

    bool ReadString(const char*& szOut)
    {
        szOut = m_pCursor;
        unsigned int uiSize = strlen(szOut) + 1;
        if (uiSize > m_uiRemaining)
        {
            szOut = aDefault_009dea08;
            m_uiRemaining = 0;
            return false;
        }
        m_uiRemaining -= uiSize;
        m_pCursor = szOut + uiSize;
        return true;
    }

    bool ReadU32(unsigned int& out)
    {
        if (m_uiRemaining < 4)
        {
            m_uiRemaining = 0;
            return false;
        }
        out = *(const unsigned int*)m_pCursor;
        m_uiRemaining -= 4;
        m_pCursor += 4;
        return true;
    }

    bool ReadU8(unsigned char& out)
    {
        if (m_uiRemaining < 1)
        {
            m_uiRemaining = 0;
            return false;
        }
        out = *(const unsigned char*)m_pCursor;
        m_uiRemaining -= 1;
        m_pCursor += 1;
        return true;
    }
};

// src: GUESS (confidence: low)
class MessageHandler_0079ee00
{
public:
    typedef void (MessageHandler_0079ee00::*Handler)(const char*, unsigned int, unsigned int);

    void Dispatch(Handler fn, MessageReader_0079ee00& reader);

private:
    int m_dummy;
};

// src: GUESS (confidence: low)
void MessageHandler_0079ee00::Dispatch(Handler fn, MessageReader_0079ee00& reader)
{
    const char* a;
    unsigned int b;
    unsigned int c;
    bool ok = reader.ReadString(a) & reader.ReadU32(b);
    if (ok & reader.ReadU32(c))
        (this->*fn)(a, b, c);
}
