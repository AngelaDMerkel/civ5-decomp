// c5d-cflags: -/GL
// src: GUESS (confidence: low) [0x007d2aa0]
class Unk_006684c0
{
public:
    char pad[0x0f];
    char m_f0f;
    char m_f10;
    // src: GUESS (confidence: high) [0x007d2aa0]
    void Clear(int unused);
};

// src: GUESS (confidence: low) [0x02c70cd0]
struct NetSlotEntry_007d1b00
{
    Unk_006684c0 m_state;
    char m_pad[0x18 - sizeof(Unk_006684c0)];
};

// src: GUESS (confidence: low) [0x02c70cd0]
extern NetSlotEntry_007d1b00 g_netTable_02c70cd0[64];
// src: GUESS (confidence: low) [0x02c712d6]
extern bool g_bFlag_02de0446;
// src: GUESS (confidence: low) [0x02c712d5]
extern bool g_bFlag_02de0445;
// src: GUESS (confidence: low) [0x02c712d4]
extern bool g_netFlag_02c712d4;

// src: GUESS (confidence: low) [0x007d1340]
void ResetNetSlots_007d1340(int value)
{
    g_bFlag_02de0446 = false;
    g_bFlag_02de0445 = false;
    g_netFlag_02c712d4 = false;
    for (int i = 0; i < 64; ++i)
        g_netTable_02c70cd0[i].m_state.Clear(value);
}
