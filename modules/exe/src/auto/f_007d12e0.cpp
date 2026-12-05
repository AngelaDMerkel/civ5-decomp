// c5d-cflags: -/GL
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// src: GUESS (confidence: low) [0x007d2a20]
class NetSlotState_007d2a20
{
public:
    // src: GUESS (confidence: low) [0x007d2a20]
    void Init(int index);
};

// src: GUESS (confidence: low) [0x02c70cd0]
struct NetSlotEntry_007d1b00
{
    NetSlotState_007d2a20 m_state;
    char m_pad[0x18 - sizeof(NetSlotState_007d2a20)];
};

// src: GUESS (confidence: low) [0x02c70cd0]
extern NetSlotEntry_007d1b00 g_netTable_02c70cd0[64];
// src: GUESS (confidence: low) [0x02c712d0]
extern int g_netValue_02c712d0;
// src: GUESS (confidence: low) [0x02c712d6]
extern bool g_bFlag_02de0446;
// src: GUESS (confidence: low) [0x02c712d5]
extern bool g_bFlag_02de0445;
// src: GUESS (confidence: low) [0x02c712d4]
extern bool g_netFlag_02c712d4;
// src: GUESS (confidence: low) [0x02c712d7]
extern bool g_bFlag_02de0447;
// src: GUESS (confidence: low) [0x02c712d8]
extern LONG g_value_02de0448;
// src: GUESS (confidence: low) [0x02c712dc]
extern int g_value_02de044c;
// src: GUESS (confidence: low) [0x02896480]
extern volatile LONG g_netSpin_02896480;

// src: GUESS (confidence: low) [0x007d12e0]
void ResetNetState_007d12e0()
{
    g_bFlag_02de0446 = false;
    g_bFlag_02de0445 = false;
    g_netFlag_02c712d4 = false;
    g_netValue_02c712d0 = -1;
    for (int i = 0; i < 64; ++i)
        g_netTable_02c70cd0[i].m_state.Init(i);
    g_value_02de044c = 0;
    g_value_02de0448 = 0;
    if (g_bFlag_02de0447)
    {
        g_netSpin_02896480 = 0;
        g_bFlag_02de0447 = false;
    }
}
