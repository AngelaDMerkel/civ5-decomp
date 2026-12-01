// c5d-cflags: -/GL -/EHsc
#include "LuaApi.h"
#include "Database/Connection.h"
#include "Database/Results.h"

// src: GUESS (confidence: low)
struct EngineOwner_00767030
{
    unsigned char m_pad[0xaf8];
    // src: GUESS (confidence: medium)
    Database::Connection m_db; // +0xaf8
};

// src: GUESS (confidence: low) [0x00b49338]
extern EngineOwner_00767030* g_pEngineOwner_00767030;

// src: GUESS (confidence: medium) [0x00767030]
int lGetActivatedModVersion_00767030(lua_State* L)
{
    const char* modID = luaL_checklstring(L, 1, 0);
    Database::Connection& db = g_pEngineOwner_00767030->m_db;
    lua_pushnil(L);
    Database::Results kResults(0);
    if (db.Execute(kResults, "SELECT Version from Mods where ModID = ? and Activated = 1 LIMIT 1", -1))
    {
        kResults.Bind(1, modID, -1, false);
        while (kResults.Step())
            lua_pushinteger(L, kResults.GetInt(0));
    }
    return 1;
}
