// CCallback<SteamStatsListener_004a1390, UserStatsStored_t>::Register (Steam callback 1102).

#include "SteamCallback.h"

// src: LIB
struct UserStatsStored_t { enum { k_iCallback = 1102 }; };

// The game object that listens for Steam user-stats callbacks (single inheritance, so its
// member function pointers are 4 bytes).
// src: GUESS (confidence: low)
class SteamStatsListener_004a1390 {
};

// src: LIB 0x004a13d0
template void CCallback<SteamStatsListener_004a1390, UserStatsStored_t, false>::Register(
    SteamStatsListener_004a1390*, void (SteamStatsListener_004a1390::*)(UserStatsStored_t*));
