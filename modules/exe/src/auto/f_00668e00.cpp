#include <new>

extern "C" {
// src: LIB
__declspec(dllimport) long __stdcall InterlockedExchangeAdd(volatile long* Addend, long Value);
}

// src: GUESS (confidence: low)
struct TraceEntry_00668e00 {
    int m_size;
    int m_type;
    int m_08;
    int m_0c;

    TraceEntry_00668e00(int iSize, int iType) : m_size(iSize), m_type(iType), m_08(0), m_0c(0) {}
};

// src: GUESS (confidence: low)
struct TraceTriple_00668e00 {
    short m_sX;
    short m_sY;
    short m_sZ;

    TraceTriple_00668e00() : m_sX(0), m_sY(0), m_sZ(0) {}
};

// src: GUESS (confidence: low)
struct TraceTriples_00668e00 {
    short m_sCount;
    // src: GUESS (confidence: low)
    TraceTriple_00668e00 m_akTriples[64];   // +0x2
};

// src: GUESS (confidence: low)
struct TraceRing_00668e00 {
    struct Bank {
        volatile long m_offset;
        char m_pad[0x7c];
        char m_data[0x400000];
    } m_banks[2];
    int m_active;

    TraceTriples_00668e00* AllocateTriples();
};

// src: GUESS (confidence: low) [0x00668e00]
TraceTriples_00668e00* TraceRing_00668e00::AllocateTriples()
{
    Bank* bank = &m_banks[m_active & 1];
    void* pMem = bank->m_data + InterlockedExchangeAdd(&bank->m_offset, 0x200);
    new (pMem) TraceEntry_00668e00(0x200, 0x51);
    return new ((TraceEntry_00668e00*)pMem + 1) TraceTriples_00668e00;
}
