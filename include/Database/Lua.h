// Database::Scripting::Lua: Lua bindings for the game database.
#pragma once
#include "DatabaseAPI.h"

struct lua_State;

namespace Database {
class Connection;
class Results;

namespace Scripting {

// src: EXE
class Lua {
public:
    // src: EXE [0x1000b4b0]
    CVGAMEDATABASE_API static int lCollectMemoryUsage(lua_State* L);
    // src: EXE [0x1000b4c0]
    CVGAMEDATABASE_API static Results* PushDatabaseQuery(lua_State* L, Connection* pConnection, const char* szSQL);
};

}  // namespace Scripting
}  // namespace Database
