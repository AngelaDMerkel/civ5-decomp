#include "LuaApi.h"

// src: SDK
int l_Add(lua_State* L);
// src: GUESS (confidence: medium)
int l_Call_0076df20(lua_State* L);
// src: SDK
int l_Count(lua_State* L);
// src: SDK
int l_Remove(lua_State* L);
// src: SDK
int l_RemoveAll(lua_State* L);

// src: EXE [0x0099cf84]
extern const char g_szAdd_0099cf84[];
// src: EXE [0x0099cf88]
extern const char g_szCall_0099cf88[];
// src: EXE [0x0099cf90]
extern const char g_szCount_0099cf90[];
// src: EXE [0x0099cf98]
extern const char g_szRemove_0099cf98[];
// src: EXE [0x0099cfa0]
extern const char g_szRemoveAll_0099cfa0[];

// Fills the table at `table` with the event methods; Call gets its own upvalue.
// src: GUESS (confidence: low) [0x0076e100]
void RegisterEventMethods_0076e100(lua_State* L, int table, int callUpvalue, int upvalue)
{
    lua_pushstring(L, g_szAdd_0099cf84);
    lua_pushvalue(L, upvalue);
    lua_pushcclosure(L, l_Add, 1);
    lua_rawset(L, table);
    lua_pushstring(L, g_szCall_0099cf88);
    lua_pushvalue(L, callUpvalue);
    lua_pushcclosure(L, l_Call_0076df20, 1);
    lua_rawset(L, table);
    lua_pushstring(L, g_szCount_0099cf90);
    lua_pushvalue(L, upvalue);
    lua_pushcclosure(L, l_Count, 1);
    lua_rawset(L, table);
    lua_pushstring(L, g_szRemove_0099cf98);
    lua_pushvalue(L, upvalue);
    lua_pushcclosure(L, l_Remove, 1);
    lua_rawset(L, table);
    lua_pushstring(L, g_szRemoveAll_0099cfa0);
    lua_pushvalue(L, upvalue);
    lua_pushcclosure(L, l_RemoveAll, 1);
    lua_rawset(L, table);
}
