#include <string.h>

// src: GUESS (confidence: low)
struct MessageReader_0079d7d0
{
    // src: GUESS (confidence: medium)
    const char* m_pCursor;
    // src: GUESS (confidence: medium)
    unsigned int m_uiRemaining;

    bool ReadFloat(float& out)
    {
        if (m_uiRemaining < 4)
        {
            m_uiRemaining = 0;
            return false;
        }
        memcpy(&out, m_pCursor, sizeof(out));
        m_uiRemaining -= 4;
        m_pCursor += 4;
        return true;
    }
};

// src: GUESS (confidence: low)
class MessageHandler_0079d7d0
{
public:
    typedef void (MessageHandler_0079d7d0::*Handler)(float, float, float);

    void Dispatch(Handler fn, MessageReader_0079d7d0& reader);

private:
    int m_dummy;
};

// src: GUESS (confidence: low)
void MessageHandler_0079d7d0::Dispatch(Handler fn, MessageReader_0079d7d0& reader)
{
    float a;
    float b;
    float c;
    bool ok = reader.ReadFloat(a) & reader.ReadFloat(b);
    if (ok & reader.ReadFloat(c))
        (this->*fn)(a, b, c);
}
