// src: GUESS (confidence: low)
struct SourceInfo_00561d40 {
    int m_i00;
    // src: GUESS (confidence: low)
    int m_iC;        // +0x04
    int m_i08;
    // src: GUESS (confidence: low)
    int m_iD;        // +0x0c
    // src: GUESS (confidence: low)
    int m_iA;        // +0x10
    // src: GUESS (confidence: low)
    int m_iB;        // +0x14
};

// src: GUESS (confidence: low)
struct LinkInfo_00561d40 {
    // src: GUESS (confidence: low)
    int m_iId;       // +0x00
    // src: GUESS (confidence: low)
    int m_iA;        // +0x04
    // src: GUESS (confidence: low)
    int m_iB;        // +0x08
    // src: GUESS (confidence: low)
    int m_iC;        // +0x0c
    // src: GUESS (confidence: low)
    int m_iD;        // +0x10
};

// src: GUESS (confidence: low)
struct LinkSlot_00561d40 {
    unsigned char m_pad0[0x140];
    // src: GUESS (confidence: low)
    LinkInfo_00561d40 m_kLink;  // +0x140
    unsigned char m_pad154[0x15c - 0x154];
};

// src: GUESS (confidence: low)
struct LinkTable_00561d40 {
    unsigned char m_pad0[0x13d4];
    // src: GUESS (confidence: low)
    LinkSlot_00561d40* m_pSlots;    // +0x13d4
    unsigned char m_pad13d8[4];
    // src: GUESS (confidence: low)
    unsigned int m_uiNumSlots;      // +0x13dc

    void SetLink(unsigned int uiIndex, const SourceInfo_00561d40* pInfo);
};

// src: GUESS (confidence: low) [0x00561d40]
void LinkTable_00561d40::SetLink(unsigned int uiIndex, const SourceInfo_00561d40* pInfo)
{
    if (m_pSlots != 0 && uiIndex < m_uiNumSlots)
    {
        LinkInfo_00561d40& kLink = m_pSlots[uiIndex].m_kLink;
        kLink.m_iC = pInfo->m_iC;
        kLink.m_iA = pInfo->m_iA;
        kLink.m_iB = pInfo->m_iB;
        kLink.m_iD = pInfo->m_iD;
        kLink.m_iId = -1;
    }
}
