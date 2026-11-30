#include <new>

// src: SDK [0x00939414]
extern "C" __declspec(dllimport) long __stdcall InterlockedExchangeAdd(long volatile* Addend, long Value);

// src: GUESS (confidence: low)
struct BlockHeader_004961a0 {
    int m_iSize;
    int m_iType;
    int m_i08;
    int m_i0C;

    BlockHeader_004961a0(int iSize, int iType) : m_iSize(iSize), m_iType(iType), m_i08(0), m_i0C(0) {}
};

// src: GUESS (confidence: low)
struct TraceHandle_004961a0 {
    // src: GUESS (confidence: low)
    int m_iId;                    // +0x0
    // src: GUESS (confidence: low)
    unsigned int m_uiIndex : 20;  // +0x4
    // src: GUESS (confidence: low)
    unsigned int m_uiKind : 4;
    // src: GUESS (confidence: low)
    unsigned int m_uiOwner : 8;

    TraceHandle_004961a0()
    {
        m_uiKind = 0;
        m_uiOwner = 0;
        m_iId = 0;
        m_uiIndex = 0;
    }
};

// src: GUESS (confidence: low)
struct TraceHandlePair_004961a0 {
    TraceHandle_004961a0 m_kFirst;
    TraceHandle_004961a0 m_kSecond;
};

// src: GUESS (confidence: low)
struct BlockArena_004961a0 {
    long m_lUsed;
    unsigned char m_pad4[0x80 - 4];
    unsigned char m_abData[0x400000];
};

// src: GUESS (confidence: low)
struct DoubleArena_004961a0 {
    BlockArena_004961a0 m_akArenas[2];
    unsigned int m_uiCurrent;           // +0x800100

    TraceHandlePair_004961a0* AllocateHandlePair();
};

// src: GUESS (confidence: low) [0x004961a0]
TraceHandlePair_004961a0* DoubleArena_004961a0::AllocateHandlePair()
{
    BlockArena_004961a0* pArena = &m_akArenas[m_uiCurrent & 1];
    void* pMem = pArena->m_abData + InterlockedExchangeAdd(&pArena->m_lUsed, 0x80);
    new (pMem) BlockHeader_004961a0(0x80, 0x89);
    return new ((BlockHeader_004961a0*)pMem + 1) TraceHandlePair_004961a0;
}
