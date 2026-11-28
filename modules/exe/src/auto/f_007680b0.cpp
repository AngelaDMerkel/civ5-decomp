// c5d-cflags: -/EHsc +/GS- -/GL
#include "Database/Connection.h"
#include "Database/Results.h"
#include "LuaApi.h"

struct Sub76c800;

// Same layout as in f_0076c800.cpp, plus the game database at +0xaf8.
// src: GUESS (confidence: low)
struct Global76c800 {
    unsigned char pad[0xaf8];
    // src: GUESS (confidence: medium)
    Database::Connection m_db;                                  // +0xaf8
    unsigned char pad2[0x1460 - 0xaf8 - sizeof(Database::Connection)];
    Sub76c800* sub;                                             // +0x1460
};

extern Global76c800* g_global_76c800;

// Lua: GetGameVersionRelationships(modID, version) -> array of
// { Type, MinVersion, MaxVersion }.
// src: GUESS 0x007680b0 (confidence: medium)
int __cdecl GetGameVersionRelationships_007680b0(lua_State* L)
{
    const char* szModID = luaL_checklstring(L, 1, 0);
    int iVersion = luaL_checkinteger(L, 2);
    Database::Connection& kDB = g_global_76c800->m_db;
    Database::Results kResults(0);
    if (kDB.Execute(kResults,
            "SELECT Type, MinVersion, MaxVersion from GameVersionRelationships where ModID = ? and Version = ?",
            -1)) {
        kResults.Bind(1, szModID, false);
        kResults.Bind(2, iVersion);
        lua_createtable(L, 0, 0);
        int i = 1;
        while (kResults.Step()) {
            int iType = kResults.GetInt(0);
            int iMinVersion = kResults.GetInt(1);
            int iMaxVersion = kResults.GetInt(2);
            lua_createtable(L, 0, 0);
            lua_pushinteger(L, iType);
            lua_setfield(L, -2, "Type");
            lua_pushinteger(L, iMinVersion);
            lua_setfield(L, -2, "MinVersion");
            lua_pushinteger(L, iMaxVersion);
            lua_setfield(L, -2, "MaxVersion");
            lua_rawseti(L, -2, i);
            ++i;
        }
        return 1;
    }
    return 0;
}
