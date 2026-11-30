// src: GUESS (confidence: low)
struct EventHandler_00493ba0 {
    // src: GUESS (confidence: low)
    void (__cdecl* m_pfnHandle)(void* pPayload, void* pContext);
    // src: GUESS (confidence: low)
    void* m_pContext;
};

// src: GUESS (confidence: low)
struct EventRecord_00493ba0 {
    // src: GUESS (confidence: low)
    unsigned int m_uiSize;   // +0x00
    // src: GUESS (confidence: low)
    int m_iType;             // +0x04
    unsigned char m_pad8[8];
    // src: GUESS (confidence: low)
    unsigned char m_abPayload[1];  // +0x10
};

// src: GUESS (confidence: low)
struct EventBuffer_00493ba0 {
    // src: GUESS (confidence: low)
    unsigned int m_uiUsed;             // +0x00
    unsigned char m_pad4[0x80 - 4];
    // src: GUESS (confidence: low)
    unsigned char m_abData[1];         // +0x80
};

// src: GUESS (confidence: low) [0x00493ba0]
void __stdcall DispatchEvents_00493ba0(EventBuffer_00493ba0* pBuffer, const EventHandler_00493ba0* pHandlers)
{
    if (pBuffer->m_uiUsed != 0)
    {
        unsigned char* pCur = pBuffer->m_abData;
        unsigned char* pEnd = pBuffer->m_abData + pBuffer->m_uiUsed;
        while (pCur != pEnd)
        {
            EventRecord_00493ba0* pRecord = (EventRecord_00493ba0*)pCur;
            const EventHandler_00493ba0& kHandler = pHandlers[pRecord->m_iType];
            kHandler.m_pfnHandle(pRecord->m_abPayload, kHandler.m_pContext);
            pCur += pRecord->m_uiSize;
        }
    }
}
