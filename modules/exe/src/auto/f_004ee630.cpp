// c5d-cflags: -/arch:SSE2

// src: GUESS (confidence: low)
struct Matrix_004ee630 {
    float m[16];
};

// src: GUESS (confidence: low)
struct Placement_004ee630 {
    // src: GUESS (confidence: low)
    unsigned int m_bFlag : 1;        // +0x00
    // src: GUESS (confidence: low)
    unsigned int m_uiBits : 31;
    // src: GUESS (confidence: low)
    int m_iId;                       // +0x04
    // src: GUESS (confidence: low)
    float m_fA;                      // +0x08
    // src: GUESS (confidence: low)
    float m_fB;                      // +0x0c
    // src: GUESS (confidence: low)
    Matrix_004ee630 m_kTransform;    // +0x10
    // src: GUESS (confidence: low)
    int m_iExtra;                    // +0x50

    Placement_004ee630& operator=(const Placement_004ee630& kOther);
};

// src: GUESS (confidence: low) [0x004ee630]
Placement_004ee630& Placement_004ee630::operator=(const Placement_004ee630& kOther)
{
    m_bFlag = kOther.m_bFlag;
    m_uiBits = kOther.m_uiBits;
    m_iId = kOther.m_iId;
    m_fA = kOther.m_fA;
    m_fB = kOther.m_fB;
    m_kTransform = kOther.m_kTransform;
    m_iExtra = kOther.m_iExtra;
    return *this;
}
