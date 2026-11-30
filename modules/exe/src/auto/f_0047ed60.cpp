// True unless the process is a 32-bit process on 64-bit Windows (WOW64). Where
// IsWow64Process doesn't exist or fails, it answers true.

#include <windows.h>

// src: GUESS (confidence: medium) [0x0047ed60]
bool IsNotWow64Process_0047ed60()
{
    if (GetProcAddress(GetModuleHandleA("Kernel32.dll"), "IsWow64Process") != 0)
    {
        BOOL isWow64;
        if (IsWow64Process(GetCurrentProcess(), &isWow64) != FALSE)
        {
            bool notWow64 = isWow64 == FALSE;
            return notWow64;
        }
    }
    return true;
}
