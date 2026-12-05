// c5d-cflags: +/GS-
#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x007c5ff0]
class NetSlotMessage_007c5ff0
{
public:
    // src: GUESS (confidence: low) [0x007c5ff0]
    NetSlotMessage_007c5ff0(int slot);

    char m_data[0x34];
};

// src: GUESS (confidence: low) [0x007d3080]
class Host_005e88c0
{
public:
    void* m_callee;
    // src: GUESS (confidence: low) [0x007d3080]
    void Send(NetSlotMessage_007c5ff0* message);
};

// src: GUESS (confidence: low) [0x02c712e4]
extern Host_005e88c0* g_netHost_02c712e4;
// src: GUESS (confidence: low) [0x02c712d6]
extern bool g_bFlag_02de0446;

// src: GUESS (confidence: low) [0x007d1970]
void ResetNetSlot_007d1970(int slot, bool flag);

// src: GUESS (confidence: low) [0x007d2400]
void RequestSlotResync_007d2400(int slot)
{
    if (slot == -1)
        return;
    GameObject_0042c640* game = CreateHandle_0042c640().Detach();
    if (game->GetValue0C() != slot || !g_bFlag_02de0446)
    {
        ResetNetSlot_007d1970(slot, true);
        NetSlotMessage_007c5ff0 message(slot);
        g_netHost_02c712e4->Send(&message);
    }
    game->Release();
}
