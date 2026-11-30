#include <string.h>

// src: SDK [0x0093926c]
extern "C" __declspec(dllimport) unsigned long __stdcall GetEnvironmentVariableA(const char* lpName, char* lpBuffer, unsigned long nSize);

// src: GUESS (confidence: medium)
typedef void (__cdecl* IttErrorHandler_00407070)(int iError, const char* szDetail);

// src: GUESS (confidence: medium)
extern IttErrorHandler_00407070 g_pfnIttErrorHandler;
// src: GUESS (confidence: medium)
extern char g_szIttEnvBuffer[0x1000];

// src: GUESS (confidence: medium) [0x00407070]
const char* GetIttNotifyLibraryName()
{
    memset(g_szIttEnvBuffer, 0, sizeof(g_szIttEnvBuffer));
    unsigned long uiLength = GetEnvironmentVariableA("INTEL_LIBITTNOTIFY32", g_szIttEnvBuffer, sizeof(g_szIttEnvBuffer) - 1);
    if (uiLength >= sizeof(g_szIttEnvBuffer))
    {
        if (g_pfnIttErrorHandler)
            g_pfnIttErrorHandler(4, "INTEL_LIBITTNOTIFY32");
        return "libittnotify.dll";
    }
    if (uiLength != 0)
        return g_szIttEnvBuffer;
    return "libittnotify.dll";
}
