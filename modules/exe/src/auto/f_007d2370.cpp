#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x007d3080]
class Host_005e88c0
{
public:
    void* m_callee;
    // src: GUESS (confidence: high) [0x007d3080]
    void VirtualCall(int arg);
};

// src: GUESS (confidence: low) [0x02c712e4]
extern Host_005e88c0* g_netHost_02c712e4;
// src: GUESS (confidence: low) [0x02c712d6]
extern bool g_bFlag_02de0446;
// src: GUESS (confidence: low) [0x02c712d4]
extern bool g_netFlag_02c712d4;

// src: GUESS (confidence: low) [0x007d1ef0]
bool CheckNetTurn_007d1ef0(int value);

// src: GUESS (confidence: low) [0x007d2370]
bool NetTurnUpdate_007d2370(int arg)
{
    bool ok = true;
    GameObject_0042c640* game = CreateHandle_0042c640().Detach();
    int value = game->GetValue0C();
    game->Release();
    if (g_bFlag_02de0446 && !g_netFlag_02c712d4)
        ok = CheckNetTurn_007d1ef0(value);
    g_netHost_02c712e4->VirtualCall(arg);
    return ok;
}
