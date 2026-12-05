// c5d-cflags: -/EHsc
#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x02c712d0]
extern int g_netValue_02c712d0;

// src: GUESS (confidence: low) [0x007d1420]
bool AllNetSlotsReady_007d1420();
// src: GUESS (confidence: low) [0x007d1540]
bool AllNetSlotsSynced_007d1540();

// src: COMMUNITY [0x007d21a0]
bool CanAdvanceTurn()
{
    if (AllNetSlotsReady_007d1420() && AllNetSlotsSynced_007d1540())
    {
        GameObject_0042c640* game = CreateHandle_0042c640().Detach();
        if (g_netValue_02c712d0 == game->GetValue14() || !CreateHandle_004455d0()->GetFlagD4())
        {
            game->Release();
            return true;
        }
        game->Release();
    }
    return false;
}
