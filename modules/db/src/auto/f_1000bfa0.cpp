#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"
#include "Database/Results.h"
#include "LuaApi.h"

namespace Database {
namespace Scripting {

// src: EXE
struct Lua {
    // src: EXE [0x1000be80]
    static void __cdecl PushDatabaseTable(lua_State* L, Connection& kDB, const char* szTableName);
};

// Looks up a row by key (upvalue 1: the connection, upvalue 2: a prepared
// query), pushes it as a table and caches it in the table at index 1.
// src: GUESS [0x1000bfa0] (confidence: low)
int __cdecl LuaRowLookup_1000bfa0(lua_State* L) {
    Connection* pDB = (Connection*)lua_touserdata(L, lua_upvalueindex(1));
    Results* pResults = *(Results**)lua_touserdata(L, lua_upvalueindex(2));
    const char* szKey = lua_tolstring(L, 2, 0);
    lua_pushnil(L);
    pResults->Bind(1, szKey, true);
    if (pResults->Step()) {
        Lua::PushDatabaseTable(L, *pDB, szKey);
        if (lua_type(L, -1) != LUA_TNIL) {
            lua_pushvalue(L, 2);
            lua_pushvalue(L, -2);
            lua_rawset(L, 1);
        }
    }
    pResults->Reset();
    return 1;
}

}  // namespace Scripting
}  // namespace Database
