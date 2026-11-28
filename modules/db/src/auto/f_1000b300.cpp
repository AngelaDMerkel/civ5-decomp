#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"
#include "LuaApi.h"

namespace Database {
namespace Scripting {

// The table's length: runs the row-count query held in upvalue 1.
// src: GUESS [0x1000b300] (confidence: medium)
int __cdecl LuaTableCount_1000b300(lua_State* L) {
    Results** ppResults = (Results**)lua_touserdata(L, lua_upvalueindex(1));
    if (ppResults == 0) {
        luaL_error(L, "SQL Length query up-value is missing!");
        return 0;
    }
    Results* pResults = *ppResults;
    if (pResults == 0) {
        luaL_error(L, "Failed to cast up-value to Database::Results");
        return 0;
    }
    if (!pResults->Step()) {
        luaL_error(L, "An error occurred calculating the table length.");
        return 0;
    }
    lua_pushnumber(L, (double)pResults->GetInt(0));
    pResults->Reset();
    return 1;
}

}  // namespace Scripting
}  // namespace Database
