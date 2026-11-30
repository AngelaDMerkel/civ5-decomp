// Polls the last (up to four) GPU queries in a ring, newest first, and returns
// the sequence number of the first one whose data is ready.

// src: SDK (D3D11)
struct ID3D11Asynchronous;

// Only the slots this file calls are named; the rest keep the vtable layout.
// src: SDK (D3D11)
struct ID3D11DeviceContext {
    virtual void __stdcall Slot00() = 0; virtual void __stdcall Slot01() = 0;
    virtual void __stdcall Slot02() = 0; virtual void __stdcall Slot03() = 0;
    virtual void __stdcall Slot04() = 0; virtual void __stdcall Slot05() = 0;
    virtual void __stdcall Slot06() = 0; virtual void __stdcall Slot07() = 0;
    virtual void __stdcall Slot08() = 0; virtual void __stdcall Slot09() = 0;
    virtual void __stdcall Slot10() = 0; virtual void __stdcall Slot11() = 0;
    virtual void __stdcall Slot12() = 0; virtual void __stdcall Slot13() = 0;
    virtual void __stdcall Slot14() = 0; virtual void __stdcall Slot15() = 0;
    virtual void __stdcall Slot16() = 0; virtual void __stdcall Slot17() = 0;
    virtual void __stdcall Slot18() = 0; virtual void __stdcall Slot19() = 0;
    virtual void __stdcall Slot20() = 0; virtual void __stdcall Slot21() = 0;
    virtual void __stdcall Slot22() = 0; virtual void __stdcall Slot23() = 0;
    virtual void __stdcall Slot24() = 0; virtual void __stdcall Slot25() = 0;
    virtual void __stdcall Slot26() = 0; virtual void __stdcall Slot27() = 0;
    virtual void __stdcall Slot28() = 0;
    virtual long __stdcall GetData(ID3D11Asynchronous* async, void* data, unsigned int size,
                                   unsigned int flags) = 0;
};

// src: GUESS (confidence: medium) [0x02ea1444]
extern ID3D11DeviceContext* g_pImmediateContext_02ea1444;

// src: GUESS (confidence: low)
// src: GUESS (confidence: low)
template <class T, unsigned int N>
struct Ring_00823c40 {
    T m_items[N];

    inline T& operator[](unsigned int i) { return m_items[i % N]; }
};

// src: GUESS (confidence: low)
struct QueryRing_00823c40 {
    Ring_00823c40<ID3D11Asynchronous*, 4> m_queries;
    unsigned int m_issued;

    unsigned int PollLatest(void* data);
};

// src: GUESS (confidence: low) [0x00823c40]
unsigned int QueryRing_00823c40::PollLatest(void* data)
{
    unsigned int count = m_issued < 4 ? m_issued : 4;
    for (unsigned int i = 0; i < count; ++i)
    {
        if (g_pImmediateContext_02ea1444->GetData(m_queries[m_issued - i], data, 8, 1) != 1)
            return m_issued - i;
    }
    return 0;
}
