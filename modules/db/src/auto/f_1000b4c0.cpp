// c5d-cflags: -/EHsc -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Lua.h"
#include "Database/Connection.h"
#include "Database/Results.h"
#include "LuaApi.h"

// src: GUESS 0x1000b1e0 (confidence: medium)
int ResultsGC_1000b1e0(lua_State* L);

namespace Database {
namespace Scripting {

Results* Lua::PushDatabaseQuery(lua_State* L, Connection* pConnection, const char* szSQL) {
    Results* pResults = new Results(0);
    if (pResults != 0) {
        if (pConnection->Execute(*pResults, szSQL, -1)) {
            Results** ppUserData = (Results**)lua_newuserdata(L, 4);
            *ppUserData = pResults;
            lua_createtable(L, 0, 0);
            lua_pushcclosure(L, ResultsGC_1000b1e0, 0);
            lua_setfield(L, -2, "__gc");
            lua_setmetatable(L, -2);
        } else {
            delete pResults;
            pResults = 0;
            lua_pushnil(L);
        }
    } else {
        luaL_error(L, "Failed to allocate Database::Results object.");
    }
    return pResults;
}

}  // namespace Scripting
}  // namespace Database
