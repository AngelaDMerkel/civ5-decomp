#include <new>

extern "C" {
// src: LIB
__declspec(dllimport) long __stdcall InterlockedExchangeAdd(volatile long* Addend, long Value);
}

// src: GUESS (confidence: low)
struct TraceHeader_00656530 {
    int m_size;
    int m_type;
    int m_08;
    int m_0c;
};

// src: GUESS (confidence: low)
struct TraceVec4_00656530 {
    float x, y, z, w;

    TraceVec4_00656530() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
};

// src: GUESS (confidence: low)
struct TraceRing_00656530 {
    struct Bank {
        volatile long m_offset;
        char m_pad[0x7c];
        char m_data[0x400000];
    } m_banks[2];
    int m_active;

    TraceVec4_00656530* AllocVec4();
};

// src: GUESS (confidence: low) [0x00656530]
TraceVec4_00656530* TraceRing_00656530::AllocVec4()
{
    Bank* bank = &m_banks[m_active & 1];
    long off = InterlockedExchangeAdd(&bank->m_offset, 0x80);
    TraceHeader_00656530* header = (TraceHeader_00656530*)(bank->m_data + off);
    if (header != 0)
    {
        header->m_size = 0x80;
        header->m_type = 0x21;
        header->m_08 = 0;
        header->m_0c = 0;
    }
    return new (header + 1) TraceVec4_00656530();
}
