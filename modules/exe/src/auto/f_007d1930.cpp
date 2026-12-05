// c5d-cflags: -/GL
#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x02c712d0]
extern int g_netValue_02c712d0;

// src: GUESS (confidence: low) [0x007d1930]
void StoreNetValue_007d1930()
{
    GameObject_0042c640* game = CreateHandle_0042c640().Detach();
    g_netValue_02c712d0 = game->GetValue14();
    game->Release();
}
