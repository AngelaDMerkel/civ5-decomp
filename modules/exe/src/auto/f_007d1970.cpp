#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x007d2ad0]
struct NetPlayerState_007d2ad0
{
    int m_playerId;
    char m_pad04[0x0b];
    bool m_ready;
    char m_pad10[0x08];

    void SetReady(bool ready);
};

// src: GUESS (confidence: low) [0x02c70cd0]
struct NetSlotEntry_007d1b00
{
    NetPlayerState_007d2ad0 m_state;
};

// src: GUESS (confidence: low) [0x02c70cd0]
extern NetSlotEntry_007d1b00 g_netTable_02c70cd0[64];
// src: GUESS (confidence: low) [0x02c712d6]
extern bool g_bFlag_02de0446;

// src: GUESS (confidence: low) [0x007d1970]
void ResetNetSlot_007d1970(int slot, bool flag)
{
    GameObject_0042c640* game = CreateHandle_0042c640().Detach();
    if (slot == game->GetValue0C())
        g_bFlag_02de0446 = flag;
    g_netTable_02c70cd0[slot].m_state.SetReady(false);
    game->Release();
}
