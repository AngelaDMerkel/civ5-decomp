#include "LuaApi.h"

// src: SDK [0x009393a0]
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);

// src: GUESS (confidence: low)
struct LuaPathArg_006daf30 {
    // src: GUESS (confidence: low)
    wchar_t m_wszPath[260];   // +0x000
    // src: GUESS (confidence: low)
    bool m_bFlag;             // +0x208
};

// src: GUESS (confidence: low) [0x006daf30]
void ReadLuaPathArg_006daf30(lua_State* L, LuaPathArg_006daf30* pOut)
{
    pOut->m_wszPath[0] = 0;
    pOut->m_bFlag = true;
    int iTop = lua_gettop(L);
    if (iTop >= 1)
    {
        const char* szPath = lua_tolstring(L, 1, 0);
        if (szPath)
            MultiByteToWideChar(65001, 0, szPath, -1, pOut->m_wszPath, 260);
        if (iTop >= 2)
            pOut->m_bFlag = lua_toboolean(L, 2) != 0;
    }
}
