#include "LuaApi.h"

// src: GUESS (confidence: low)
class EngineUtility_0076c1c0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    // src: GUESS (confidence: low)
    virtual void ShowPopup(int a, int b, const char* text, int c, int d, int e, int f, int g, int h);
};

// src: GUESS (confidence: low)
struct EngineOwner_0076c1c0
{
    char m_pad0000[0x1460];
    // src: GUESS (confidence: medium)
    EngineUtility_0076c1c0* m_pEngineUtility; // +0x1460
};

// src: GUESS (confidence: low) [0x00b49338]
extern EngineOwner_0076c1c0* g_pEngineOwner_0076c1c0;

// src: GUESS (confidence: low) [0x0076c1c0]
int lShowPopup_0076c1c0(lua_State* L)
{
    int a = luaL_checkinteger(L, 1);
    int b = luaL_checkinteger(L, 2);
    const char* text = lua_tolstring(L, 3, 0);
    int c = luaL_checkinteger(L, 4);
    int d = luaL_checkinteger(L, 5);
    int e = luaL_checkinteger(L, 6);
    int f = luaL_checkinteger(L, 7);
    int g = luaL_checkinteger(L, 8);
    int h = luaL_checkinteger(L, 9);
    g_pEngineOwner_0076c1c0->m_pEngineUtility->ShowPopup(a, b, text, c, d, e, f, g, h);
    return 0;
}
