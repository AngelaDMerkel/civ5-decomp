#include "LuaApi.h"

// src: GUESS (confidence: low)
class EngineUtility_0076bca0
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
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    // src: GUESS (confidence: low)
    virtual void SetOptions(int a, int b, int c, int d, bool e, bool f, bool g, bool h);
};

// src: GUESS (confidence: low)
struct EngineOwner_0076bca0
{
    char m_pad0000[0x1460];
    // src: GUESS (confidence: medium)
    EngineUtility_0076bca0* m_pEngineUtility; // +0x1460
};

// src: GUESS (confidence: low) [0x00b49338]
extern EngineOwner_0076bca0* g_pEngineOwner_0076bca0;

// src: GUESS (confidence: low) [0x0076bca0]
int lSetOptions_0076bca0(lua_State* L)
{
    int a = lua_tointeger(L, 1);
    int b = lua_tointeger(L, 2);
    int c = lua_tointeger(L, 3);
    int d = lua_tointeger(L, 4);
    bool e = lua_toboolean(L, 5) != 0;
    bool f = lua_toboolean(L, 6) != 0;
    bool g = lua_toboolean(L, 7) != 0;
    bool h = lua_toboolean(L, 8) != 0;
    g_pEngineOwner_0076bca0->m_pEngineUtility->SetOptions(a, b, c, d, e, f, g, h);
    return 0;
}
