// src: GUESS (confidence: low) [0x007d2ac0]
class FieldHolder_0047f5d0
{
public:
    // src: GUESS (confidence: low) [0x007d2ac0]
    bool GetFlag() const;
};

// src: GUESS (confidence: low) [0x02c70cd0]
struct NetSlotEntry_007d1b00
{
    FieldHolder_0047f5d0 m_state;
    char m_pad[0x18 - sizeof(FieldHolder_0047f5d0)];
};

// src: GUESS (confidence: low) [0x02c70cd0]
extern NetSlotEntry_007d1b00 g_netTable_02c70cd0[64];

// src: GUESS (confidence: low) [0x007d1260]
bool SlotFlag_007d1260(int index)
{
    return g_netTable_02c70cd0[index].m_state.GetFlag();
}
