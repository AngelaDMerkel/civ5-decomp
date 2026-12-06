// c5d-cflags: -/O2 -/Ob1 +/Od +/GF
#include <windows.h>

extern "C" {
// src: LIB
int __cdecl strcpy_s(char* dest, unsigned int size, const char* src);
}

// src: GUESS (confidence: medium) [0x00891f60]
void* __stdcall AllocCallback_00891f60(unsigned int size);

// src: SDK
struct ADLVersionsInfo
{
    char strDriverVer[256];
    char strCatalystVersion[256];
    char strCatalystWebLink[256];
};

// src: SDK
typedef int (*ADL_MAIN_CONTROL_CREATE)(void* (__stdcall* callback)(unsigned int), int iEnumConnectedAdapters);
// src: SDK
typedef int (*ADL_MAIN_CONTROL_DESTROY)();
// src: SDK
typedef int (*ADL_GRAPHICS_VERSIONS_GET)(ADLVersionsInfo* lpVersionsInfo);

// Copies the AMD driver and Catalyst version strings into out (two 256-byte fields).
// src: GUESS (confidence: medium) [0x007f8010]
int GetAmdDriverVersion_007f8010(char* out)
{
    ADL_MAIN_CONTROL_CREATE ADL_Main_Control_Create = 0;
    ADL_MAIN_CONTROL_DESTROY ADL_Main_Control_Destroy = 0;
    ADL_GRAPHICS_VERSIONS_GET ADL_Graphics_Versions_Get = 0;
    ADLVersionsInfo versionsInfo = {0};
    int iResult = 1;
    HMODULE hModule;

    if (!out)
        return 0;
    hModule = LoadLibraryA("atiadlxx.dll");
    if (!hModule)
        hModule = LoadLibraryA("atiadlxy.dll");
    if (!hModule)
        return 0;
    ADL_Main_Control_Create = (ADL_MAIN_CONTROL_CREATE)GetProcAddress(hModule, "ADL_Main_Control_Create");
    ADL_Main_Control_Destroy = (ADL_MAIN_CONTROL_DESTROY)GetProcAddress(hModule, "ADL_Main_Control_Destroy");
    ADL_Graphics_Versions_Get = (ADL_GRAPHICS_VERSIONS_GET)GetProcAddress(hModule, "ADL_Graphics_Versions_Get");
    if (!ADL_Main_Control_Create || !ADL_Main_Control_Destroy || !ADL_Graphics_Versions_Get)
        return 0;
    if (ADL_Main_Control_Create(AllocCallback_00891f60, 1))
        return 0;
    if (ADL_Graphics_Versions_Get(&versionsInfo))
        return 0;
    strcpy_s(out, 0x100, versionsInfo.strDriverVer);
    strcpy_s(out + 0x100, 0x100, versionsInfo.strCatalystVersion);
    ADL_Main_Control_Destroy();
    FreeLibrary(hModule);
    return iResult;
}
