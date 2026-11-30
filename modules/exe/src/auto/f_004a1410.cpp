// CCallback<SteamStatsListener_004a1390, UserAchievementStored_t>::Register (Steam callback 1103).

#include "SteamCallback.h"

// src: LIB
struct UserAchievementStored_t { enum { k_iCallback = 1103 }; };

// The game object that listens for Steam user-stats callbacks (single inheritance, so its
// member function pointers are 4 bytes).
// src: GUESS (confidence: low)
class SteamStatsListener_004a1390 {
};

// src: LIB 0x004a1410
template void CCallback<SteamStatsListener_004a1390, UserAchievementStored_t, false>::Register(
    SteamStatsListener_004a1390*, void (SteamStatsListener_004a1390::*)(UserAchievementStored_t*));
