// src: GUESS (confidence: medium) [0x00619670]
#include <new>
#include <windows.h>

struct Item_00619670
{
    int m_f0;
    int m_f4;
    int m_f8;
    int m_fc;
    int m_f10;
    float m_f14;
    float m_f18;
    float m_f1c;
    float m_f20;

    Item_00619670()
        : m_f0(0)
        , m_f4(-1)
        , m_f8(0)
        , m_fc(0)
        , m_f10(0)
        , m_f14(0.0f)
        , m_f18(0.0f)
        , m_f1c(0.0f)
        , m_f20(0.0f)
    {
    }
};

struct Header_00619670
{
    int m_f0;
    int m_f4;
    int m_f8;
    int m_fc;
};

struct Buf_00619670
{
    long m_data[0x400080 / 4];
};

struct Pool_00619670
{
    Buf_00619670 m_bufs[2];
    int m_idx;

    Item_00619670* Alloc();
};

// src: GUESS (confidence: medium) [0x00619670]
Item_00619670* Pool_00619670::Alloc()
{
    long* base = m_bufs[m_idx & 1].m_data;
    LONG off = InterlockedExchangeAdd(base, 0x80);
    Header_00619670* hdr = reinterpret_cast<Header_00619670*>(reinterpret_cast<char*>(base) + off + 0x80);
    if (hdr)
    {
        hdr->m_f0 = 0x80;
        hdr->m_f4 = 1;
        hdr->m_f8 = 0;
        hdr->m_fc = 0;
    }
    return new (hdr + 1) Item_00619670();
}
