#include <new>

// src: SDK [0x00939414]
extern "C" __declspec(dllimport) long __stdcall InterlockedExchangeAdd(long volatile* Addend, long Value);

// src: GUESS (confidence: low)
struct BlockHeader_00496140 {
    int m_iSize;   // +0x0
    int m_iType;   // +0x4
    int m_i08;     // +0x8
    int m_i0C;     // +0xc

    BlockHeader_00496140(int iSize, int iType) : m_iSize(iSize), m_iType(iType), m_i08(0), m_i0C(0) {}
};

// src: GUESS (confidence: low)
struct BlockBody_00496140 {
    int m_ai[4];

    BlockBody_00496140() { m_ai[0] = 0; m_ai[1] = 0; m_ai[2] = 0; m_ai[3] = 0; }
};

// src: GUESS (confidence: low)
struct BlockArena_00496140 {
    // src: GUESS (confidence: low)
    long m_lUsed;                       // +0x0
    unsigned char m_pad4[0x80 - 4];
    // src: GUESS (confidence: low)
    unsigned char m_abData[0x400000];   // +0x80
};

// src: GUESS (confidence: low)
struct DoubleArena_00496140 {
    // src: GUESS (confidence: low)
    BlockArena_00496140 m_akArenas[2];  // +0x000000
    // src: GUESS (confidence: low)
    unsigned int m_uiCurrent;           // +0x800100

    BlockBody_00496140* AllocateBlock();
};

// src: GUESS (confidence: low) [0x00496140]
BlockBody_00496140* DoubleArena_00496140::AllocateBlock()
{
    BlockArena_00496140* pArena = &m_akArenas[m_uiCurrent & 1];
    void* pMem = pArena->m_abData + InterlockedExchangeAdd(&pArena->m_lUsed, 0x80);
    new (pMem) BlockHeader_00496140(0x80, 0x6b);
    return new ((BlockHeader_00496140*)pMem + 1) BlockBody_00496140;
}
