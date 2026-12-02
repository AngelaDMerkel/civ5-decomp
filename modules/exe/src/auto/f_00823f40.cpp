// src: SDK (D3D11)
struct IUnknown_00823f40
{
    virtual long __stdcall QueryInterface(const void* riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// src: GUESS (confidence: low) [0x02ea1450]
extern IUnknown_00823f40* g_apStatesA_02ea1450[];
// src: GUESS (confidence: low) [0x02ea1850]
extern IUnknown_00823f40* g_apStatesB_02ea1850[];
// src: GUESS (confidence: low) [0x02ea18d0]
extern IUnknown_00823f40* g_apStatesC_02ea18d0[];
// src: GUESS (confidence: low) [0x02ea1cd0]
extern IUnknown_00823f40* g_apStatesD_02ea1cd0[];
// src: GUESS (confidence: low) [0x02ea20dc]
extern unsigned int g_uStatesA_02ea20dc;
// src: GUESS (confidence: low) [0x02ea20e0]
extern unsigned int g_uStatesB_02ea20e0;
// src: GUESS (confidence: low) [0x02ea20e4]
extern unsigned int g_uStatesC_02ea20e4;

// Releases every cached state object and empties the caches.
// src: GUESS (confidence: low)
void __cdecl ReleaseStateCaches_00823f40()
{
    unsigned int i;
    for (i = 0; i < g_uStatesA_02ea20dc; ++i)
    {
        if (g_apStatesA_02ea1450[i])
            g_apStatesA_02ea1450[i]->Release();
        g_apStatesA_02ea1450[i] = 0;
    }
    for (i = 0; i < g_uStatesB_02ea20e0; ++i)
    {
        if (g_apStatesB_02ea1850[i])
            g_apStatesB_02ea1850[i]->Release();
        g_apStatesB_02ea1850[i] = 0;
    }
    for (i = 0; i < g_uStatesC_02ea20e4; ++i)
    {
        if (g_apStatesC_02ea18d0[i])
            g_apStatesC_02ea18d0[i]->Release();
        g_apStatesC_02ea18d0[i] = 0;
        if (g_apStatesD_02ea1cd0[i])
            g_apStatesD_02ea1cd0[i]->Release();
        g_apStatesD_02ea1cd0[i] = 0;
    }
    g_uStatesA_02ea20dc = 0;
    g_uStatesB_02ea20e0 = 0;
    g_uStatesC_02ea20e4 = 0;
}
