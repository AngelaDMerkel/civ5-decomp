#include "SteamCallback.h"

// src: LIB 0x00493d60
template void CCallback<SteamOverlayListener_00493d10, GameLobbyJoinRequested_t, false>::Register(
    SteamOverlayListener_00493d10*, void (SteamOverlayListener_00493d10::*)(GameLobbyJoinRequested_t*));
