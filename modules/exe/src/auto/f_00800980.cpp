// c5d-cflags: -/O2 -/Ob1 +/Od

// src: GUESS (confidence: low)
struct Inner_00800980 {
    unsigned char m_pad0[0x130];
    // src: GUESS (confidence: low)
    int m_iValue;                 // +0x130
};

// src: GUESS (confidence: low)
struct Middle_00800980 {
    unsigned char m_pad0[0x12c];
    // src: GUESS (confidence: low)
    Inner_00800980* m_pInner;     // +0x12c
};

// src: GUESS (confidence: low)
struct Outer_00800980 {
    unsigned char m_pad0[0x44];
    // src: GUESS (confidence: low)
    Middle_00800980* m_pMiddle;   // +0x44
};

// src: GUESS (confidence: low) [0x00800980]
int GetInnerValue_00800980(Outer_00800980* pOuter)
{
    return pOuter->m_pMiddle->m_pInner ? pOuter->m_pMiddle->m_pInner->m_iValue : 0;
}
