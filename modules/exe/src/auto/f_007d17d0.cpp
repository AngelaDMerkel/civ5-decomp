// c5d-cflags: -/EHsc
#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x007d2c20]
struct NetPlayerSlot_007d2c20
{
    char m_pad0[0x14];
    int m_value;

    bool Matches() const;
};

// src: GUESS (confidence: low) [0x02c70cd0]
struct NetSlotEntry_007d1b00
{
    NetPlayerSlot_007d2c20 m_slot;
};

// src: GUESS (confidence: low) [0x02c70cd0]
extern NetSlotEntry_007d1b00 g_netTable_02c70cd0[64];

// src: GUESS (confidence: low) [0x007d3080]
class Host_005e88c0
{
public:
    void* m_callee;
    // src: GUESS (confidence: low) [0x007d30f0]
    int IsSlotReady(int slot);
};

// src: GUESS (confidence: low) [0x02c712e4]
extern Host_005e88c0* g_netHost_02c712e4;

// src: GUESS (confidence: low) [0x007d17d0]
int CountSyncedSlots_007d17d0()
{
    int count = 0;
    if (CreateHandle_004455d0()->GetFlagD4())
    {
        for (int i = 0; i < 64; ++i)
        {
            PlayerObject_0040c140* player = CreateHandle_0040c140(i).Detach();
            int ready = g_netHost_02c712e4->IsSlotReady(i);
            if (player->GetFlag18() && ready && g_netTable_02c70cd0[i].m_slot.Matches())
                ++count;
            player->Release();
        }
    }
    return count;
}
