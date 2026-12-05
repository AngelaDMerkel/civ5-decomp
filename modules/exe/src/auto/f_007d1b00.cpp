#include "GameHandle_0042c640.h"

// src: GUESS (confidence: low) [0x007bb070]
class FieldHolder_0076e5c0
{
public:
    int GetValue() const;

    char pad0[0x04];
    int m_value;
};

// src: GUESS (confidence: low) [0x02c70cd0]
struct NetSlotEntry_007d1b00
{
    FieldHolder_0076e5c0 m_holder;
    char m_pad08[0x10];
};

// src: GUESS (confidence: low) [0x02c70cd0]
extern NetSlotEntry_007d1b00 g_netTable_02c70cd0[64];

// src: GUESS (confidence: low) [0x007d1b00]
bool NetSlotMatches_007d1b00(int index)
{
    GameObject_0042c640* game = CreateHandle_0042c640().Detach();
    bool result = g_netTable_02c70cd0[index].m_holder.GetValue() == game->GetValue14();
    game->Release();
    return result;
}
