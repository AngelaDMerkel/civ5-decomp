#include <intrin.h>

// src: GUESS (confidence: low)
void __cdecl Impl_00821150();
// src: GUESS (confidence: low)
void __cdecl ImplSSE41_00821160();

// src: GUESS (confidence: low)
extern void (__cdecl* g_pfnImpl_02ea2100)();

// Picks the SSE4.1 version when CPUID reports it.
// src: GUESS 0x00935c10 (confidence: low)
void __cdecl SelectImpl_00935c10()
{
    int aiInfo[4];
    __cpuid(aiInfo, 1);
    void (__cdecl* pfn)();
    if ((aiInfo[2] & 0x80000) == 0)
        pfn = Impl_00821150;
    else
        pfn = ImplSSE41_00821160;
    g_pfnImpl_02ea2100 = pfn;
}
