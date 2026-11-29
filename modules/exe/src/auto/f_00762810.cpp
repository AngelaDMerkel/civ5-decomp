// c5d-review: the field names are file-local arrays: the original has its own copies of
// "Type" and "DisplayName" (this file was built without string pooling), and named arrays
// give those copies stable symbols where /GF- literals only get $SG numbers.
#include "Localization/Language.h"
#include "Localization/StringDictionary.h"

// src: LIB
struct lua_State;
// src: LIB
extern "C" void lua_createtable(lua_State* L, int narr, int nrec);
// src: LIB
extern "C" void lua_pushstring(lua_State* L, const char* s);
// src: LIB
extern "C" void lua_setfield(lua_State* L, int idx, const char* k);

// src: GUESS (confidence: medium)
static const char s_szType[] = "Type";
// src: GUESS (confidence: medium)
static const char s_szDisplayName[] = "DisplayName";

// Lua: returns { Type = <language type>, DisplayName = <its display name> } for the
// current language.
// src: EXE [0x00762810]
int l_GetCurrentLanguage_005e1170(lua_State* L)
{
    const Localization::StringDictionary& kDictionary = Localization::GetStringDictionary();
    unsigned int uiIndex = kDictionary.GetCurrentLanguageIndex();
    const Localization::Language& kLanguage = Localization::GetCurrentLanguage();

    lua_createtable(L, 0, 2);
    lua_pushstring(L, kLanguage.GetType());
    lua_setfield(L, -2, s_szType);
    lua_pushstring(L, kDictionary.GetLanguageDisplayName(uiIndex));
    lua_setfield(L, -2, s_szDisplayName);
    return 1;
}
