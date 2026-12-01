extern "C" {
// src: LIB
__declspec(dllimport) long __stdcall InterlockedExchangeAdd(volatile long* Addend, long Value);
}

// src: GUESS (confidence: low)
struct TraceEntry_00668db0 {
    TraceEntry_00668db0(int size, int type) : m_size(size), m_type(type), m_08(0), m_0c(0) {}

    int m_size;
    int m_type;
    int m_08;
    int m_0c;
};

// src: GUESS (confidence: low)
struct TraceRing_00668db0 {
    struct Bank {
        volatile long m_offset;
        char m_pad[0x7c];
        char m_data[0x400000];
    } m_banks[2];
    int m_active;
    char m_pad800104[0x7c];
};

// src: GUESS (confidence: low)
struct TraceValue_00619a20 {
    TraceValue_00619a20() : m_value(0) {}

    int m_value;
};

// src: GUESS (confidence: low) [0x01893980]
extern int g_currentHandler_00668db0;
// src: GUESS (confidence: low) [0x01894600]
extern TraceRing_00668db0 g_traceRings_00668db0[];

inline void* operator new(unsigned int, void* p) { return p; }

// src: GUESS (confidence: medium) [0x00619a20]
TraceValue_00619a20* AllocTraceValue_00619a20() {
    TraceRing_00668db0* ring = &g_traceRings_00668db0[g_currentHandler_00668db0];
    TraceRing_00668db0::Bank* bank = &ring->m_banks[ring->m_active & 1];
    long off = InterlockedExchangeAdd(&bank->m_offset, 0x80);
    char* p = bank->m_data + off;
    new (p) TraceEntry_00668db0(0x80, 0xa);
    return new (p + sizeof(TraceEntry_00668db0)) TraceValue_00619a20();
}
