#include <string>
#include <vector>
#include <utility>

// src: GUESS (confidence: medium)
struct Stream_0082bde0
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    // src: GUESS (confidence: low)
    virtual unsigned GetRemaining();

    // src: GUESS (confidence: low) [0x00478e80]
    void Read(void* out);
    // src: GUESS (confidence: low) [0x00479570]
    void Read16(void* out);
};

// src: GUESS (confidence: medium) [0x007dac90]
struct Record_007dac90
{
    char m_pad[0x30];
    // src: GUESS (confidence: medium) [0x007dac90]
    void ReadFrom(Stream_0082bde0* stream);
};

// src: GUESS (confidence: low) [0x0082b530]
class Class_0082b530
{
public:
    // src: GUESS (confidence: low) [0x0082b530]
    void CallSlot(void* p);
    char m_pad[0x30];
};

// src: GUESS (confidence: medium) [0x006d7db0]
Stream_0082bde0& ReadIntOp_006d7db0(Stream_0082bde0& stream, int& out);
// src: GUESS (confidence: low) [0x007d0e50]
void ReadStringPairs_007d0e50(Stream_0082bde0& stream, std::vector<std::pair<std::string, std::string> >& pairs);

// src: GUESS (confidence: low) [0x007d1140]
struct NetMessage_007d1140 : Record_007dac90
{
    // src: GUESS (confidence: low) [0x007d1140]
    void Read(Stream_0082bde0* stream);

    int m_30;
    short m_34;
    short m_36;
    Class_0082b530 m_list;
    std::vector<std::pair<std::string, std::string> > m_68;
};

void NetMessage_007d1140::Read(Stream_0082bde0* stream)
{
    Record_007dac90::ReadFrom(stream);
    ReadIntOp_006d7db0(*stream, m_30);
    stream->Read16(&m_34);
    stream->Read16(&m_36);
    ReadStringPairs_007d0e50(*stream, m_68);
    while (stream->GetRemaining() > 0)
    {
        int item;
        stream->Read(&item);
        m_list.CallSlot(&item);
    }
}
