#include <windows.h>

// A dynamically loaded helper library: its cleanup entry point, the context it is
// passed, and the module handle.
// src: GUESS (confidence: low)
extern char g_helperContext_05f01cb8[4];
// src: GUESS (confidence: low)
extern void (__cdecl* g_pfnHelperCleanup_05f01cbc)(void* pContext);
// src: GUESS (confidence: low)
extern HMODULE g_hHelperLibrary_05f01cc0;
// src: GUESS (confidence: low)
extern DWORD g_dwTlsIndex_05f01ce0;

// Shuts the helper library down, unloads it, and frees the thread-local slot.
// src: GUESS 0x00402e80 (confidence: low)
void ShutdownHelperLibrary_00402e80()
{
    if (g_hHelperLibrary_05f01cc0 != 0) {
        g_pfnHelperCleanup_05f01cbc(g_helperContext_05f01cb8);
        if (g_hHelperLibrary_05f01cc0 != 0) {
            FreeLibrary(g_hHelperLibrary_05f01cc0);
        }
        g_hHelperLibrary_05f01cc0 = 0;
    }
    TlsFree(g_dwTlsIndex_05f01ce0);
    g_dwTlsIndex_05f01ce0 = 0;
}
