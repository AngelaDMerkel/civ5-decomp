// c5d-cflags: -/EHsc
#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x007d2b90]
struct NetPlayerState_007d2b90
{
    int m_playerId;
    char m_pad04[0x0c];
    bool m_flag;
    int m_value;

    void Reset(bool flag);
};

// src: GUESS (confidence: low) [0x007d2b90]
void NetPlayerState_007d2b90::Reset(bool flag)
{
    int id = m_playerId;
    PlayerObject_0040c140* player = CreateHandle_0040c140(id).Detach();
    player->SetValueB0(600);
    GameObject_0042c640* game = CreateHandle_0042c640().Detach();
    m_value = game->GetValue14();
    m_flag = flag;
    game->Release();
    player->Release();
}
