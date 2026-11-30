// src: GUESS (confidence: low)
struct Callback_006da3f0 {
    // src: GUESS (confidence: low)
    int m_iUserA;                                            // +0x0
    // src: GUESS (confidence: low)
    int m_iUserB;                                            // +0x4
    // src: GUESS (confidence: low)
    void (__cdecl* m_pfn)(void* pContext, int iUserB, int iUserA);  // +0x8
};

// src: GUESS (confidence: low)
struct CallbackList_006da3f0 {
    // src: GUESS (confidence: low)
    Callback_006da3f0 m_akCallbacks[16];  // +0x00
    // src: GUESS (confidence: low)
    unsigned int m_uiNumCallbacks;        // +0xc0

    CallbackList_006da3f0() : m_uiNumCallbacks(0) {}
};

// src: GUESS (confidence: low) [0x006da3f0]
void InvokeCallbacks_006da3f0(void* pContext)
{
    static CallbackList_006da3f0 s_kCallbacks;
    for (unsigned int i = 0; i < s_kCallbacks.m_uiNumCallbacks; ++i)
    {
        Callback_006da3f0& kCallback = s_kCallbacks.m_akCallbacks[i];
        kCallback.m_pfn(pContext, kCallback.m_iUserB, kCallback.m_iUserA);
    }
}
