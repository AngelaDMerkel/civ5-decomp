#include <string.h>

// src: GUESS (confidence: low)
struct DirtyBlock_004a8ae0 {
    // src: GUESS (confidence: low)
    __int64 m_aiData[16];  // +0x00
    // src: GUESS (confidence: low)
    bool m_bDirty;         // +0x80

    DirtyBlock_004a8ae0() : m_bDirty(true) {}
};

// src: GUESS (confidence: low)
struct DirtyPairBlock_004a8ae0 {
    // src: GUESS (confidence: low)
    __int64 m_aiDataA[16];  // +0x00
    // src: GUESS (confidence: low)
    __int64 m_aiDataB[16];  // +0x80
    // src: GUESS (confidence: low)
    bool m_bDirty;          // +0x100

    DirtyPairBlock_004a8ae0() : m_bDirty(true) {}
};

// src: GUESS (confidence: low)
struct Counters_004a8ae0 {
    // src: GUESS (confidence: low)
    int m_iValue0;  // +0x0
    // src: GUESS (confidence: low)
    int m_iValue1;  // +0x4
    // src: GUESS (confidence: low)
    int m_iValue2;  // +0x8

    Counters_004a8ae0()
    {
        m_iValue1 = 0;
        m_iValue2 = 0;
        m_iValue0 = 0;
    }
};

// src: GUESS (confidence: low)
struct BufferSet_004a8ae0 {
    // src: GUESS (confidence: low)
    DirtyBlock_004a8ae0 m_kBlockA;      // +0x000
    // src: GUESS (confidence: low)
    DirtyPairBlock_004a8ae0 m_kBlockB;  // +0x088
    // src: GUESS (confidence: low)
    DirtyBlock_004a8ae0 m_kBlockD;      // +0x190
    // src: GUESS (confidence: low)
    Counters_004a8ae0 m_kCounters;      // +0x218

    BufferSet_004a8ae0();
};

// src: GUESS (confidence: low) [0x004a8ae0]
BufferSet_004a8ae0::BufferSet_004a8ae0()
{
    memset(m_kBlockA.m_aiData, 0, sizeof(m_kBlockA.m_aiData));
    memset(m_kBlockB.m_aiDataA, 0, sizeof(m_kBlockB.m_aiDataA));
    memset(m_kBlockB.m_aiDataB, 0, sizeof(m_kBlockB.m_aiDataB));
    memset(m_kBlockD.m_aiData, 0, sizeof(m_kBlockD.m_aiData));
}
