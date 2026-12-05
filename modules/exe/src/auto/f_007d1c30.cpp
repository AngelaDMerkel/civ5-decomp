// c5d-cflags: -/EHsc
#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x007d3080]
class Host_005e88c0
{
public:
    void* m_callee;
    // src: GUESS (confidence: low) [0x007d30f0]
    int IsSlotReady(int slot);
    // src: GUESS (confidence: low) [0x007d5540]
    bool IsSlotLoaded(int slot);
};

// src: GUESS (confidence: low) [0x02c712e4]
extern Host_005e88c0* g_netHost_02c712e4;

// src: GUESS (confidence: low) [0x007d1c30]
int CountLoadingSlots_007d1c30()
{
    int count = 0;
    if (CreateHandle_004455d0()->GetFlagD4())
    {
        for (int i = 0; i < 64; ++i)
        {
            PlayerObject_0040c140* player = CreateHandle_0040c140(i).Detach();
            int ready = g_netHost_02c712e4->IsSlotReady(i);
            if (player->GetFlag18() && ready && !g_netHost_02c712e4->IsSlotLoaded(i))
                ++count;
            player->Release();
        }
    }
    return count;
}
