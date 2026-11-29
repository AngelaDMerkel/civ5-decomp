#include "SteamCallback.h"

// src: LIB 0x00493d10
template void CCallback<SteamOverlayListener_00493d10, GameOverlayActivated_t, false>::Register(
    SteamOverlayListener_00493d10*, void (SteamOverlayListener_00493d10::*)(GameOverlayActivated_t*));
