// c5d-cflags: +/GS-
#include "Unk_00b86290.h"

// src: SDK [0x009393a0]
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
// src: SDK [0x009399dc]
extern "C" __declspec(dllimport) void* __stdcall WinHttpOpen(const wchar_t* pszAgentW, unsigned long dwAccessType, const wchar_t* pszProxyW, const wchar_t* pszProxyBypassW, unsigned long dwFlags);

WinHttpHandle_00b86290::WinHttpHandle_00b86290(const char* szUserAgent)
    : m_handle(0)
{
    wchar_t wszUserAgent[256];
    if (szUserAgent)
        MultiByteToWideChar(65001, 0, szUserAgent, -1, wszUserAgent, 256);
    m_handle = WinHttpOpen(0, 0, 0, 0, 0x10000000);
}
