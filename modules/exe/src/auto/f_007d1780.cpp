#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x02c712d5]
extern bool g_bFlag_02de0445;

// src: GUESS (confidence: low) [0x007d1780]
void SetNetFlag45IfMatches_007d1780(int value, bool flag)
{
    GameObject_0042c640* game = CreateHandle_0042c640().Detach();
    if (value == game->GetValue0C())
        g_bFlag_02de0445 = flag;
    game->Release();
}
