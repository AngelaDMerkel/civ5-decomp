#include "LuaApi.h"

// src: SDK [0x009393a0]
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);

// src: GUESS (confidence: low)
struct LuaPathArg_006daec0 {
    // src: GUESS (confidence: low)
    wchar_t m_wszPath[260];   // +0x000
    // src: GUESS (confidence: low)
    bool m_bFlag;             // +0x208
};

// src: GUESS (confidence: low) [0x006daec0]
void ReadLuaPathArg_006daec0(lua_State* L, LuaPathArg_006daec0* pOut)
{
    pOut->m_wszPath[0] = 0;
    pOut->m_bFlag = false;
    int iTop = lua_gettop(L);
    if (iTop >= 1)
    {
        const char* szPath = luaL_checklstring(L, 1, 0);
        if (szPath)
            MultiByteToWideChar(65001, 0, szPath, -1, pOut->m_wszPath, 260);
        if (iTop >= 2)
            pOut->m_bFlag = lua_toboolean(L, 2) != 0;
    }
}
