// c5d-cflags: -/EHsc +/GS- -/GL
// "Type", "MinVersion" and "MaxVersion" have their own copies here, apart from the ones
// f_007680b0.cpp uses, so they are declared at their addresses.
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

// src: EXE [0x0099bd08]
extern const char g_szType_0099bd08[];
// src: EXE [0x0099bd1c]
extern const char g_szMinVersion_0099bd1c[];
// src: EXE [0x0099bd28]
extern const char g_szMaxVersion_0099bd28[];

// Lua: GetDlcRelationships(modID, version) -> array of
// { Type, PackageID, MinVersion, MaxVersion }.
// src: GUESS 0x00767f20 (confidence: medium)
int __cdecl GetDlcRelationships_00767f20(lua_State* L)
{
    const char* szModID = luaL_checklstring(L, 1, 0);
    int iVersion = luaL_checkinteger(L, 2);
    Database::Connection& kDB = g_global_76c800->m_db;
    Database::Results kResults(0);
    if (kDB.Execute(kResults,
            "SELECT Type, PackageId, MinVersion, MaxVersion from DlcRelationships where ModID = ? and Version = ?",
            -1)) {
        kResults.Bind(1, szModID, false);
        kResults.Bind(2, iVersion);
        lua_createtable(L, 0, 0);
        int i = 1;
        while (kResults.Step()) {
            int iType = kResults.GetInt(0);
            const char* szPackageID = kResults.GetText(1);
            int iMinVersion = kResults.GetInt(2);
            int iMaxVersion = kResults.GetInt(3);
            lua_createtable(L, 0, 0);
            lua_pushinteger(L, iType);
            lua_setfield(L, -2, g_szType_0099bd08);
            lua_pushstring(L, szPackageID);
            lua_setfield(L, -2, "PackageID");
            lua_pushinteger(L, iMinVersion);
            lua_setfield(L, -2, g_szMinVersion_0099bd1c);
            lua_pushinteger(L, iMaxVersion);
            lua_setfield(L, -2, g_szMaxVersion_0099bd28);
            lua_rawseti(L, -2, i);
            ++i;
        }
        return 1;
    }
    return 0;
}
