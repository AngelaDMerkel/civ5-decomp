// c5d-review: the field names are file-local arrays, as in f_00762810.cpp: the original
// has its own copies of "Type" and "DisplayName" (no string pooling).
#include "Localization/StringDictionary.h"

// src: LIB
struct lua_State;
// src: LIB
extern "C" void lua_createtable(lua_State* L, int narr, int nrec);
// src: LIB
extern "C" void lua_pushstring(lua_State* L, const char* s);
// src: LIB
extern "C" void lua_setfield(lua_State* L, int idx, const char* k);
// src: LIB
extern "C" void lua_rawseti(lua_State* L, int idx, int n);

// src: GUESS (confidence: medium)
static const char s_szLanguageType[] = "Type";
// src: GUESS (confidence: medium)
static const char s_szLanguageDisplayName[] = "DisplayName";

// Lua: returns an array of { Type, DisplayName } for every supported language.
// src: EXE [0x00762890]
int l_GetSupportedLanguages_005c4d50(lua_State* L)
{
    const Localization::StringDictionary& kDictionary = Localization::GetStringDictionary();
    unsigned int uiCount = kDictionary.GetLanguageCount();

    lua_createtable(L, uiCount, 0);
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        lua_createtable(L, 0, 2);
        lua_pushstring(L, kDictionary.GetLanguageType(i));
        lua_setfield(L, -2, s_szLanguageType);
        lua_pushstring(L, kDictionary.GetLanguageDisplayName(i));
        lua_setfield(L, -2, s_szLanguageDisplayName);
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}
