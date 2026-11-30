// Finds the entry of a 16-slot global table whose key matches, or null.

// src: GUESS (confidence: low) [0x00b2a740]
struct Slot_00b2a740 {
    // src: GUESS (confidence: low) [0x00b2a740]
    int m_iKey;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
};

// src: GUESS (confidence: low) [0x00b2a740]
extern Slot_00b2a740 g_aSlots_00b2a740[16];

// src: GUESS (confidence: low) [0x007dc250]
Slot_00b2a740* FindSlot_007dc250(int iKey) {
    Slot_00b2a740* pResult = 0;
    for (unsigned int i = 0; i < 16; ++i) {
        if (g_aSlots_00b2a740[i].m_iKey == iKey) {
            pResult = &g_aSlots_00b2a740[i];
            break;
        }
    }
    return pResult;
}
