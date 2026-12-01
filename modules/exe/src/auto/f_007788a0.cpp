#include "LuaApi.h"
#include "SteamApi.h"

// src: GUESS (confidence: high) [0x007788a0]
int lSetOverlayNotificationPosition(lua_State* L)
{
    const char* const positions[] = { "top_left", "top_right", "bottom_left", "bottom_right" };
    int position = luaL_checkoption(L, 1, "bottom_right\0", positions);
    ISteamUtils* utils = SteamUtils();
    if (utils)
        utils->SetOverlayNotificationPosition((ENotificationPosition)position);
    return 0;
}
