#include <new>

extern "C" {
// src: LIB
__declspec(dllimport) long __stdcall InterlockedExchangeAdd(volatile long* Addend, long Value);
}

// src: GUESS (confidence: low)
struct TraceEntry_00668e70 {
    int m_size;
    int m_type;
    int m_08;
    int m_0c;

    TraceEntry_00668e70(int iSize, int iType) : m_size(iSize), m_type(iType), m_08(0), m_0c(0) {}
};

// src: GUESS (confidence: low)
struct TracePayload_00668e70 {
    int m_00;
    int m_04;
    int m_08;

    TracePayload_00668e70() { m_08 = 0; m_04 = 0; }
};

// src: GUESS (confidence: low)
struct TraceRing_00668e70 {
    struct Bank {
        volatile long m_offset;
        char m_pad[0x7c];
        char m_data[0x400000];
    } m_banks[2];
    int m_active;

    TracePayload_00668e70* AllocatePayload();
};

// src: GUESS (confidence: low) [0x00668e70]
TracePayload_00668e70* TraceRing_00668e70::AllocatePayload()
{
    Bank* bank = &m_banks[m_active & 1];
    void* pMem = bank->m_data + InterlockedExchangeAdd(&bank->m_offset, 0x80);
    new (pMem) TraceEntry_00668e70(0x80, 0x69);
    return new ((TraceEntry_00668e70*)pMem + 1) TracePayload_00668e70;
}
