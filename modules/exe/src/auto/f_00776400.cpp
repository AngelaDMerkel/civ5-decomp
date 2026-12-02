#include "LuaApi.h"

// src: GUESS (confidence: medium) [0x02c62f0c]
extern unsigned long g_uHeapCurrentAllocatedBytes_02c62f0c;
// src: GUESS (confidence: medium) [0x02c62f10]
extern unsigned long g_uHeapCurrentReservedBytes_02c62f10;
// src: GUESS (confidence: medium) [0x02c62f14]
extern unsigned long g_uHeapCurrentOverheadBytes_02c62f14;
// src: GUESS (confidence: medium) [0x02c62f18]
extern unsigned long g_uHeapCurrentUncommittedBytes_02c62f18;
// src: GUESS (confidence: medium) [0x02c62f1c]
extern unsigned long g_uHeapNumRegions_02c62f1c;

// The same key strings are pooled separately for the tracked-allocator variant.
// src: EXE [0x0099f814]
extern const char g_szNumRegions_0099f814[];
// src: EXE [0x0099f820]
extern const char g_szCurrentAllocatedBytes_0099f820[];
// src: EXE [0x0099f838]
extern const char g_szCurrentReservedBytes_0099f838[];
// src: EXE [0x0099f850]
extern const char g_szCurrentOverheadBytes_0099f850[];
// src: EXE [0x0099f868]
extern const char g_szCurrentUncommitedBytes_0099f868[];

// Returns a table with the main heap's region and byte counters.
// src: GUESS (confidence: medium)
int l_GetHeapMemoryUsage_00776400(lua_State* L) {
    lua_createtable(L, 0, 7);
    int tableIdx = lua_gettop(L);

    lua_pushstring(L, g_szNumRegions_0099f814);
    lua_pushinteger(L, g_uHeapNumRegions_02c62f1c);
    lua_rawset(L, tableIdx);

    lua_pushstring(L, g_szCurrentAllocatedBytes_0099f820);
    lua_pushinteger(L, g_uHeapCurrentAllocatedBytes_02c62f0c);
    lua_rawset(L, tableIdx);

    lua_pushstring(L, g_szCurrentReservedBytes_0099f838);
    lua_pushinteger(L, g_uHeapCurrentReservedBytes_02c62f10);
    lua_rawset(L, tableIdx);

    lua_pushstring(L, g_szCurrentOverheadBytes_0099f850);
    lua_pushinteger(L, g_uHeapCurrentOverheadBytes_02c62f14);
    lua_rawset(L, tableIdx);

    lua_pushstring(L, g_szCurrentUncommitedBytes_0099f868);
    lua_pushinteger(L, g_uHeapCurrentUncommittedBytes_02c62f18);
    lua_rawset(L, tableIdx);

    return 1;
}
