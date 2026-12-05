#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x007d2c70]
struct NetPlayerState_007d2c70
{
    int m_playerId;
    char m_pad04[0x14];

    void UpdateReady();
};

// src: GUESS (confidence: low) [0x02c70cd0]
struct NetSlotEntry_007d1b00
{
    NetPlayerState_007d2c70 m_state;
};

// src: GUESS (confidence: low) [0x02c70cd0]
extern NetSlotEntry_007d1b00 g_netTable_02c70cd0[64];

// src: GUESS (confidence: low) [0x007d1380]
void UpdateAllReady_007d1380()
{
    GameObject_0042c640* game = CreateHandle_0042c640().Detach();
    if (game->GetFlagB8())
    {
        for (int i = 0; i < 64; ++i)
        {
            PlayerObject_0040c140* player = CreateHandle_0040c140(i).Detach();
            if (player->IsAlive50())
                g_netTable_02c70cd0[i].m_state.UpdateReady();
            player->Release();
        }
    }
    game->Release();
}
