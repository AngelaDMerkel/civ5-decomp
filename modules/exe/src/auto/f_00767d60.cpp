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

// String literals pooled with other files' copies.
// src: GUESS (confidence: low) [0x0099bc6c]
extern const char g_szType_0099bc6c[];
// src: GUESS (confidence: low) [0x0099bc74]
extern const char g_szModID_0099bc74[];
// src: GUESS (confidence: low) [0x0099bc88]
extern const char g_szMinVersion_0099bc88[];
// src: GUESS (confidence: low) [0x0099bc94]
extern const char g_szMaxVersion_0099bc94[];

// Lua: GetModRelationships(modID, version) -> array of
// { Type, ModID, ModTitle, MinVersion, MaxVersion }.
// src: GUESS 0x00767d60 (confidence: medium)
int __cdecl GetModRelationships_00767d60(lua_State* L)
{
    const char* szModID = luaL_checklstring(L, 1, 0);
    int iVersion = luaL_checkinteger(L, 2);
    Database::Connection& kDB = g_global_76c800->m_db;
    Database::Results kResults(0);
    if (kDB.Execute(kResults,
            "SELECT Type, RelModId, RelModTitle, MinVersion, MaxVersion from ModRelationships where ModID = ? and Version = ?",
            -1)) {
        kResults.Bind(1, szModID, false);
        kResults.Bind(2, iVersion);
        lua_createtable(L, 0, 0);
        int i = 1;
        while (kResults.Step()) {
            int iType = kResults.GetInt(0);
            const char* szRelModID = kResults.GetText(1);
            const char* szRelModTitle = kResults.GetText(2);
            int iMinVersion = kResults.GetInt(3);
            int iMaxVersion = kResults.GetInt(4);
            lua_createtable(L, 0, 0);
            lua_pushinteger(L, iType);
            lua_setfield(L, -2, g_szType_0099bc6c);
            lua_pushstring(L, szRelModID);
            lua_setfield(L, -2, g_szModID_0099bc74);
            if (szRelModTitle)
                lua_pushstring(L, szRelModTitle);
            else
                lua_pushstring(L, szRelModID);
            lua_setfield(L, -2, "ModTitle");
            lua_pushinteger(L, iMinVersion);
            lua_setfield(L, -2, g_szMinVersion_0099bc88);
            lua_pushinteger(L, iMaxVersion);
            lua_setfield(L, -2, g_szMaxVersion_0099bc94);
            lua_rawseti(L, -2, i);
            ++i;
        }
        return 1;
    }
    return 0;
}
