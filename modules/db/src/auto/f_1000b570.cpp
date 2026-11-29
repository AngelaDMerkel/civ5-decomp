// c5d-cflags: -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"
#include "LuaApi.h"

namespace Database {
namespace Scripting {

// src: EXE
struct Lua {
    // src: EXE [0x1000b570]
    static void __cdecl PushDatabaseRow(lua_State* L, Results* pResults);
};

// src: GUESS [0x1000b200] (confidence: low)
int __cdecl LuaRowIndex_1000b200(lua_State* L);
// src: GUESS [0x1000b2e0] (confidence: low)
int __cdecl LuaRowNewIndex_1000b2e0(lua_State* L);

void __cdecl Lua::PushDatabaseRow(lua_State* L, Results* pResults) {
    int iColumns = pResults->ColumnCount();
    lua_createtable(L, 0, iColumns);
    lua_createtable(L, 0, 2);
    lua_createtable(L, 0, iColumns);
    for (int i = 0; i < iColumns; ++i) {
        lua_pushstring(L, pResults->ColumnName(i));
        lua_pushboolean(L, 1);
        lua_rawset(L, -3);
    }
    lua_pushcclosure(L, LuaRowIndex_1000b200, 1);
    lua_setfield(L, -2, "__index");
    lua_pushcclosure(L, LuaRowNewIndex_1000b2e0, 0);
    lua_setfield(L, -2, "__newindex");
    lua_setmetatable(L, -2);

    for (int i = 0; i < iColumns; ++i) {
        lua_pushstring(L, pResults->ColumnName(i));
        switch (pResults->ColumnType(i)) {
        case CT_INTEGER:
            lua_pushinteger(L, pResults->GetInt(i));
            break;
        case CT_FLOAT:
            lua_pushnumber(L, pResults->GetFloat(i));
            break;
        case CT_TEXT:
            lua_pushstring(L, pResults->GetText(i));
            break;
        case CT_BOOL:
            lua_pushboolean(L, pResults->GetBool(i));
            break;
        default:
            lua_pushnil(L);
            break;
        }
        lua_rawset(L, -3);
    }
}

}  // namespace Scripting
}  // namespace Database
