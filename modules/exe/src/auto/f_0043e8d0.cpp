// c5d-cflags: +/GS-
#include <winsock2.h>
#include <windows.h>
#include <mmsystem.h>

// src: GUESS (confidence: low) [0x00b41c8f]
extern bool g_bModernWindows_00b41c8f;

// Starts Winsock 2.2, raises the timer resolution and notes pre-Vista Windows.
// src: GUESS (confidence: low) [0x0043e8d0]
bool InitNetwork_0043e8d0()
{
    WSADATA kWsaData;
    if (WSAStartup(MAKEWORD(2, 2), &kWsaData) != 0)
        return false;

    if (LOBYTE(kWsaData.wVersion) != 2 || HIBYTE(kWsaData.wVersion) != 2)
    {
        WSACleanup();
        return false;
    }

    timeBeginPeriod(1);

    OSVERSIONINFOA kVersion;
    kVersion.dwOSVersionInfoSize = sizeof(kVersion);
    GetVersionExA(&kVersion);
    if (kVersion.dwMajorVersion < 6)
        g_bModernWindows_00b41c8f = false;
    return true;
}
