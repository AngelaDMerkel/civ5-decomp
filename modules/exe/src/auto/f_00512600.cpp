// c5d-cflags: -/arch:SSE2

// src: GUESS (confidence: low)
struct UnitState_00512600 {
    // src: GUESS (confidence: low)
    int m_iA;                 // +0x00
    // src: GUESS (confidence: low)
    int m_iB;                 // +0x04
    // src: GUESS (confidence: low)
    unsigned int m_bFlagA : 1;  // +0x08
    // src: GUESS (confidence: low)
    unsigned int m_bFlagB : 1;
    // src: GUESS (confidence: low)
    int m_iC;                 // +0x0c
    // src: GUESS (confidence: low)
    int m_iD;                 // +0x10
    // src: GUESS (confidence: low)
    int m_iE;                 // +0x14
    // src: GUESS (confidence: low)
    int m_iF;                 // +0x18
    // src: GUESS (confidence: low)
    int m_iG;                 // +0x1c
    // src: GUESS (confidence: low)
    float m_fA;               // +0x20
    // src: GUESS (confidence: low)
    float m_fB;               // +0x24
    // src: GUESS (confidence: low)
    float m_fC;               // +0x28
    // src: GUESS (confidence: low)
    float m_fD;               // +0x2c
    // src: GUESS (confidence: low)
    float m_fE;               // +0x30

    UnitState_00512600& operator=(const UnitState_00512600& kOther);
};

// src: GUESS (confidence: low) [0x00512600]
UnitState_00512600& UnitState_00512600::operator=(const UnitState_00512600& kOther)
{
    m_iA = kOther.m_iA;
    m_iB = kOther.m_iB;
    m_bFlagA = kOther.m_bFlagA;
    m_bFlagB = kOther.m_bFlagB;
    m_iC = kOther.m_iC;
    m_iD = kOther.m_iD;
    m_iE = kOther.m_iE;
    m_iF = kOther.m_iF;
    m_iG = kOther.m_iG;
    m_fA = kOther.m_fA;
    m_fB = kOther.m_fB;
    m_fC = kOther.m_fC;
    m_fD = kOther.m_fD;
    m_fE = kOther.m_fE;
    return *this;
}
