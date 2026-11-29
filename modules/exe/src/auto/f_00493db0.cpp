#include "SteamCallback.h"

// src: LIB 0x00493db0
template void CCallback<SteamOverlayListener_00493d10, GameServerChangeRequested_t, false>::Register(
    SteamOverlayListener_00493d10*, void (SteamOverlayListener_00493d10::*)(GameServerChangeRequested_t*));
