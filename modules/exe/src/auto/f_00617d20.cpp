// src: GUESS (confidence: low)
struct UnitState_00617d20 {
    char m_000[0x2fc];
    unsigned int m_level : 4;
    unsigned int m_pending : 1;
    unsigned int m_flagA : 1;
    unsigned int m_flagB : 1;

    inline unsigned char GetLevel() const { return m_level; }
    inline bool IsFlagA() const { return m_flagA; }
    inline bool IsFlagB() const { return m_flagB; }

    char m_300[0x318 - 0x300];
    unsigned char m_visibility;
};

// src: GUESS (confidence: low)
struct UnitFlags_00617d20 {
    unsigned int m_bits;
};

// src: GUESS (confidence: low)
class UnitFlagReader_00617d20 {
public:
    void Read(UnitState_00617d20* state, UnitFlags_00617d20* out);
};

// src: GUESS (confidence: low) [0x00617d20]
void UnitFlagReader_00617d20::Read(UnitState_00617d20* state, UnitFlags_00617d20* out)
{
    unsigned char visibility = state->m_visibility;
    int visible = (visibility & 4) ? (visibility & 2) : (visibility & 1);
    int level = visible ? state->GetLevel() : 0;
    out->m_bits = (out->m_bits & ~0xfu) | (unsigned char)level;
    if (state->IsFlagA())
        out->m_bits |= 0x20;
    else
        out->m_bits &= ~0x20u;
    if (state->IsFlagB())
        out->m_bits |= 0x40;
    else
        out->m_bits &= ~0x40u;
    if (state->m_pending)
    {
        out->m_bits |= 0x10;
        state->m_pending = 0;
    }
}
