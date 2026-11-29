// c5d-cflags: -/EHsc -/GL +/GS-
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "LuaApi.h"
#include "Database/Results.h"

namespace Database {
namespace Scripting {

// src: EXE
struct Lua {
    // src: EXE [0x1000b570]
    static void __cdecl PushDatabaseRow(lua_State* L, Results* pResults);
};

// The __index metamethod of a GameInfo table: GameInfo.Table[ID] or GameInfo.Table[Type].
// Upvalues: 1 = the select-by-ID query, 2 = the select-by-Type query, 3 = the row cache.
// src: GUESS 0x1000bb10 (confidence: medium)
int __cdecl LuaTableIndexRow_1000bb10(lua_State* L) {
    lua_pushvalue(L, 2);
    lua_rawget(L, lua_upvalueindex(3));
    if (lua_type(L, -1) != 0) {
        return 1;
    }
    lua_settop(L, -2);
    Results* pResults = 0;
    switch (lua_type(L, 2)) {
    case 3: {
        int iID = lua_tointeger(L, 2);
        if (lua_type(L, lua_upvalueindex(1)) == 0) {
            luaL_error(L, "Indexing by ID is not available for this table.");
        }
        pResults = *(Results**)lua_touserdata(L, lua_upvalueindex(1));
        pResults->Bind(1, iID);
        break;
    }
    case 4: {
        const char* szType = lua_tolstring(L, 2, 0);
        if (lua_type(L, lua_upvalueindex(2)) == 0) {
            luaL_error(L, "Indexing by type is not available for this table.");
        }
        pResults = *(Results**)lua_touserdata(L, lua_upvalueindex(2));
        pResults->Bind(1, szType, true);
        break;
    }
    default:
        luaL_argerror(L, 2, "Key must be of type 'number' or 'string'.");
        break;
    }
    lua_pushnil(L);
    if (pResults != 0) {
        if (pResults->Step()) {
            Lua::PushDatabaseRow(L, pResults);
            if (pResults->HasColumn("ID")) {
                lua_pushinteger(L, pResults->GetInt("ID"));
                lua_pushvalue(L, -2);
                lua_rawset(L, lua_upvalueindex(3));
            }
            if (pResults->HasColumn("Type")) {
                lua_pushstring(L, pResults->GetText("Type"));
                lua_pushvalue(L, -2);
                lua_rawset(L, lua_upvalueindex(3));
            }
        }
        pResults->Reset();
    }
    return 1;
}

}  // namespace Scripting
}  // namespace Database
