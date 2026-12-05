// c5d-cflags: -/EHsc
#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x02c712d6]
extern bool g_bFlag_02de0446;
// src: GUESS (confidence: low) [0x02c712d4]
extern bool g_netFlag_02c712d4;

// src: GUESS (confidence: low) [0x007d22c0]
void ClearNetFlagsForPlayer_007d22c0(int playerId)
{
    PlayerObject_0040c140* player = CreateHandle_0040c140(playerId).Detach();
    bool clear = player->GetFlag18() && CreateHandle_004455d0()->GetFlagC4();
    if (clear)
    {
        g_bFlag_02de0446 = false;
        g_netFlag_02c712d4 = false;
    }
    player->Release();
}
