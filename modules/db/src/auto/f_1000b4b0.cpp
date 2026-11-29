// c5d-cflags: -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Lua.h"

// src: GUESS (confidence: low)
void UpdateHeapStats_10006630();

namespace Database {
namespace Scripting {

int Lua::lCollectMemoryUsage(lua_State* L) {
    UpdateHeapStats_10006630();
    return 0;
}

}  // namespace Scripting
}  // namespace Database
