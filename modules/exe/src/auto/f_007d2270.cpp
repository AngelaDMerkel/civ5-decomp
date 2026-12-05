#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x02c712d0]
extern int g_netValue_02c712d0;

// src: GUESS (confidence: low) [0x007d2270]
bool NetValueMatches_007d2270()
{
    GameObject_0042c640* game = CreateHandle_0042c640().Detach();
    bool result = g_netValue_02c712d0 == game->GetValue14();
    game->Release();
    return result;
}
