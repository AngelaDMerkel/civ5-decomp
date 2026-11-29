#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0501
#endif
#include <windows.h>
#include <psapi.h>

// The game's current working-set size in bytes (0 if it can't be read).
// src: GUESS 0x00471590 (confidence: medium)
SIZE_T GetWorkingSetSize_00471590()
{
    SIZE_T uiSize = 0;
    HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, GetCurrentProcessId());
    if (hProcess == 0) {
        return uiSize;
    }
    PROCESS_MEMORY_COUNTERS_EX kCounters;
    if (GetProcessMemoryInfo(hProcess, (PROCESS_MEMORY_COUNTERS*)&kCounters, sizeof(PROCESS_MEMORY_COUNTERS))) {
        uiSize = kCounters.WorkingSetSize;
    }
    CloseHandle(hProcess);
    return uiSize;
}
