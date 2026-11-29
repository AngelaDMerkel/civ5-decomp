#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// Raises a non-continuable SEH exception for a failed HRESULT, the way ATL
// does when C++ exceptions are turned off.
// src: GUESS (confidence: medium) [0x007b7030]
__declspec(noreturn) void RaiseHResult_007b7030(HRESULT hr)
{
    DWORD code;
    if (hr == E_OUTOFMEMORY)
        code = STATUS_NO_MEMORY;
    else
        code = EXCEPTION_ILLEGAL_INSTRUCTION;
    RaiseException(code, EXCEPTION_NONCONTINUABLE, 0, NULL);
    __assume(0);
}
