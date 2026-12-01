#include <new>

extern "C" {
// src: LIB
__declspec(dllimport) long __stdcall InterlockedExchangeAdd(volatile long* Addend, long Value);
}

// src: GUESS (confidence: low)
struct TraceEntry_007d5750 {
    int m_size;
    int m_type;
    int m_08;
    int m_0c;
};

// src: GUESS (confidence: low)
struct TraceRing_007d5750 {
    struct Bank {
        volatile long m_offset;
        char m_pad[0x7c];
        char m_data[0x400000];
    } m_banks[2];
    int m_active;
    char m_pad800104[0x7c];
};

// src: GUESS (confidence: low)
struct TraceCmd93_007d5750 {
    TraceCmd93_007d5750() : m_value(0) {}
    int m_value;
};

// src: GUESS (confidence: low) [0x01893980]
extern int g_currentHandler_007d5750;
// src: GUESS (confidence: low) [0x01894600]
extern TraceRing_007d5750 g_traceRings_007d5750[];

// src: GUESS (confidence: medium) [0x007d5750]
TraceCmd93_007d5750* AllocTrace_007d5750() {
    TraceRing_007d5750* ring = &g_traceRings_007d5750[g_currentHandler_007d5750];
    TraceRing_007d5750::Bank* bank = &ring->m_banks[ring->m_active & 1];
    long off = InterlockedExchangeAdd(&bank->m_offset, 0x80);
    TraceEntry_007d5750* entry = (TraceEntry_007d5750*)(bank->m_data + off);
    if (entry != 0) {
        entry->m_size = 0x80;
        entry->m_type = 0x93;
        entry->m_08 = 0;
        entry->m_0c = 0;
    }
    return new (entry + 1) TraceCmd93_007d5750();
}
