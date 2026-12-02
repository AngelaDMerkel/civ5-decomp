// c5d-cflags: +/Od
// src: GUESS (confidence: low) [0x00b2fd1c]
extern void* g_pHookContext_00b2fd1c;
// src: GUESS (confidence: low) [0x02c72d2c]
extern int g_bHooksReady_02c72d2c;
// src: GUESS (confidence: low) [0x02c72d10]
extern void* g_pfnHook1_02c72d10;
// src: GUESS (confidence: low) [0x02c72d14]
extern void* g_pfnHook2_02c72d14;
// src: GUESS (confidence: low) [0x02c72d18]
extern void (__cdecl* g_fn_0080b300)(int, int);
// src: GUESS (confidence: low) [0x02c72d1c]
extern void (__cdecl* g_freeHook_02de1e8c)(void*);
// src: GUESS (confidence: low) [0x02c72d20]
extern void* g_pfnHook5_02c72d20;
// src: GUESS (confidence: low) [0x02c72d24]
extern void* g_pfnHook6_02c72d24;
// src: GUESS (confidence: low) [0x02c72d28]
extern void* g_pfnHook7_02c72d28;

// Installs the host callbacks; they are only marked ready when all are set.
// src: GUESS (confidence: low)
int __cdecl InstallHooks_0080b330(void* context, void* hook1, void* hook2, void (__cdecl* hook3)(int, int),
                                  void (__cdecl* freeHook)(void*), void* hook5, void* hook6, void* hook7)
{
    int ready = 0;
    g_pHookContext_00b2fd1c = context;
    g_bHooksReady_02c72d2c = 1;
    g_pfnHook1_02c72d10 = hook1;
    g_pfnHook2_02c72d14 = hook2;
    g_fn_0080b300 = hook3;
    g_freeHook_02de1e8c = freeHook;
    g_pfnHook5_02c72d20 = hook5;
    g_pfnHook6_02c72d24 = hook6;
    g_pfnHook7_02c72d28 = hook7;
    ready = g_pfnHook1_02c72d10 && g_pfnHook2_02c72d14 && g_fn_0080b300 && g_freeHook_02de1e8c &&
            g_pfnHook5_02c72d20 && g_pfnHook6_02c72d24 && g_pfnHook7_02c72d28;
    if (!ready)
        g_bHooksReady_02c72d2c = 0;
    return 0;
}
