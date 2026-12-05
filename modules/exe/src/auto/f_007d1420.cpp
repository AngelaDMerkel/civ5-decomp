// c5d-cflags: -/EHsc
#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x007d2ac0]
class FieldHolder_0047f5d0
{
public:
    bool GetFlag() const;

    char pad0[0x0f];
    bool m_value;
};

// src: GUESS (confidence: low) [0x02c70cd0]
struct NetSlotEntry_007d1b00
{
    FieldHolder_0047f5d0 m_status;
    char m_pad10[0x08];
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

// src: GUESS (confidence: low) [0x007d1420]
bool AllNetSlotsReady_007d1420()
{
    if (CreateHandle_004455d0()->GetFlagD4())
    {
        for (int i = 0; i < 64; ++i)
        {
            ObjectRef_0042c640<PlayerObject_0040c140> player(CreateHandle_0040c140(i).Detach());
            bool waiting = player->GetFlag18()
                && (CreateHandle_004455d0()->GetSlotState2FC(i) != 4 || g_netHost_02c712e4->IsSlotReady(i))
                && !g_netTable_02c70cd0[i].m_status.GetFlag();
            if (waiting)
                return false;
        }
    }
    return true;
}
