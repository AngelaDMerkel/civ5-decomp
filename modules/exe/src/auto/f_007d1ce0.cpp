// c5d-cflags: -/EHsc -/GL
#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x00693280]
class FieldHolder_00712c10
{
public:
    int GetValue() const;

    char pad0[0x08];
    int m_value;
};

// src: GUESS (confidence: low) [0x02c70cd0]
struct NetSlotEntry_007d1b00
{
    FieldHolder_00712c10 m_holder;
    char m_pad[0x18 - sizeof(FieldHolder_00712c10)];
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
    // src: GUESS (confidence: low) [0x007d5540]
    bool IsSlotLoaded(int slot);
};

// src: GUESS (confidence: low) [0x02c712e4]
extern Host_005e88c0* g_netHost_02c712e4;

// src: GUESS (confidence: low) [0x007d1ce0]
bool AllLoadingSlotsInGame_007d1ce0()
{
    if (CreateHandle_004455d0()->GetFlagD4())
    {
        ObjectRef_0042c640<GameObject_0042c640> game(CreateHandle_0042c640().Detach());
        for (int i = 0; i < 64; ++i)
        {
            ObjectRef_0042c640<PlayerObject_0040c140> player(CreateHandle_0040c140(i).Detach());
            int ready = g_netHost_02c712e4->IsSlotReady(i);
            if (player->GetFlag18() && ready && !g_netHost_02c712e4->IsSlotLoaded(i))
            {
                int value = game->GetValue14();
                if (g_netTable_02c70cd0[i].m_holder.GetValue() != value)
                    return false;
            }
        }
    }
    return true;
}
