// src: GUESS (confidence: low) [0x007d2c20]
class NetPlayerSlot_007d2c20
{
public:
    // src: GUESS (confidence: low) [0x007d2c20]
    bool Matches() const;
};

// src: GUESS (confidence: low) [0x02c70cd0]
struct NetSlotEntry_007d1b00
{
    NetPlayerSlot_007d2c20 m_state;
    char m_pad[0x18 - sizeof(NetPlayerSlot_007d2c20)];
};

// src: GUESS (confidence: low) [0x02c70cd0]
extern NetSlotEntry_007d1b00 g_netTable_02c70cd0[64];

// src: GUESS (confidence: low) [0x007d1230]
bool SlotMatches_007d1230(int index)
{
    return g_netTable_02c70cd0[index].m_state.Matches();
}
