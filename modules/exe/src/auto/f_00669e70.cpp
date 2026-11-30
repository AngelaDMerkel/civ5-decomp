// c5d-cflags: +/GS-
#include <string.h>

// src: GUESS (confidence: low)
struct TraceEvent_00669e70 {
    // src: GUESS (confidence: low)
    int m_iKind;     // +0x00
    unsigned char m_pad04[0x314 - 0x04];
};

// src: GUESS (confidence: low)
struct TraceHandler_00669e70 {
    // src: GUESS (confidence: low)
    void (__cdecl* m_pfnHandle)(TraceEvent_00669e70* pEvent, void* pContext);
    // src: GUESS (confidence: low)
    void* m_pContext;
    unsigned char m_pad8[0x600 - 8];
};

// src: GUESS (confidence: low) [0x01893980]
extern int g_currentHandler_00669e70;
// src: GUESS (confidence: low) [0x01893cb0]
extern TraceHandler_00669e70 g_traceHandlers_00669e70[];

// src: GUESS (confidence: low) [0x00669e70]
void __stdcall SendTraceEvent_00669e70(bool bBegin)
{
    TraceEvent_00669e70 kEvent;
    memset(&kEvent, 0, sizeof(kEvent));
    kEvent.m_iKind = bBegin ? 3 : 4;
    TraceHandler_00669e70& kHandler = g_traceHandlers_00669e70[g_currentHandler_00669e70];
    kHandler.m_pfnHandle(&kEvent, kHandler.m_pContext);
}
