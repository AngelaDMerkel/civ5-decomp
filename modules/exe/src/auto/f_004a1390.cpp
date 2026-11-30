// CCallback<SteamStatsListener_004a1390, UserStatsReceived_t>::Register (Steam callback 1101).

#include "SteamCallback.h"

// src: LIB
struct UserStatsReceived_t { enum { k_iCallback = 1101 }; };

// The game object that listens for Steam user-stats callbacks (single inheritance, so its
// member function pointers are 4 bytes).
// src: GUESS (confidence: low)
class SteamStatsListener_004a1390 {
};

// src: LIB 0x004a1390
template void CCallback<SteamStatsListener_004a1390, UserStatsReceived_t, false>::Register(
    SteamStatsListener_004a1390*, void (SteamStatsListener_004a1390::*)(UserStatsReceived_t*));
