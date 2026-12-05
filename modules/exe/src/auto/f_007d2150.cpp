#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x02c712d4]
extern bool g_netFlag_02c712d4;

// src: GUESS (confidence: low) [0x007d2150]
void SetNetFlagIfMatches_007d2150(int value, bool flag)
{
    GameObject_0042c640* game = CreateHandle_0042c640().Detach();
    if (value == game->GetValue0C())
        g_netFlag_02c712d4 = flag;
    game->Release();
}
