// c5d-cflags: -/EHsc
#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x007d2c70]
struct NetPlayerState_007d2c70
{
    int m_playerId;
    int m_value04;
    int m_value08;
    char m_pad0c[0x08];
    int m_value14;

    void UpdateReady();
    void Reset();
};

// src: GUESS (confidence: low) [0x007d2e40]
void NetPlayerState_007d2c70::Reset()
{
    GameObject_0042c640* game = CreateHandle_0042c640().Detach();
    bool flag = game->GetFlagB8();
    int id = m_playerId;
    PlayerObject_0040c140* player = CreateHandle_0040c140(id).Detach();
    if (flag)
    {
        int value = game->GetValue0C();
        if (player->GetValue60() != value)
            m_value14 = game->GetValue14();
    }
    m_value04 = -1;
    m_value08 = -1;
    UpdateReady();
    player->RefreshAC();
    player->Release();
    game->Release();
}
