// c5d-cflags: -/EHsc
#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x00b49338]
struct EngineOwner_0076c1c0
{
    char m_pad0000[0x1460];
    // src: GUESS (confidence: medium) [0x007d2ad0]
    EngineUtility_007d2ad0* m_pEngineUtility;
};

// src: GUESS (confidence: low) [0x00b49338]
extern EngineOwner_0076c1c0* g_pEngineOwner_0076c1c0;

// src: GUESS (confidence: low) [0x007d2ad0]
struct NetPlayerState_007d2ad0
{
    int m_playerId;
    char m_pad04[0x0b];
    bool m_ready;

    void SetReady(bool ready);
};

// src: GUESS (confidence: low) [0x007d2ad0]
void NetPlayerState_007d2ad0::SetReady(bool ready)
{
    GameObject_0042c640* game = CreateHandle_0042c640().Detach();
    bool flag = game->GetFlagB8();
    int id = m_playerId;
    PlayerObject_0040c140* player = CreateHandle_0040c140(id).Detach();
    if (flag && player->GetFlag18())
        g_pEngineOwner_0076c1c0->m_pEngineUtility->GetView()->Refresh();
    m_ready = ready;
    if (player)
        player->Release();
    game->Release();
}
