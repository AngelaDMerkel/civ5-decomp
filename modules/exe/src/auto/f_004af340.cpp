// c5d-cflags: -/GL
// c5d-pch: string
#include <string>

// src: GUESS (confidence: low)
struct ModEntry_004af340 {
    // src: GUESS (confidence: low)
    int m_iA;                 // +0x00
    // src: GUESS (confidence: low)
    int m_iB;                 // +0x04
    // src: GUESS (confidence: low)
    std::string m_strA;       // +0x08
    // src: GUESS (confidence: low)
    std::string m_strB;       // +0x24
    // src: GUESS (confidence: low)
    std::string m_strC;       // +0x40
    // src: GUESS (confidence: low)
    int m_iC;                 // +0x5c
    // src: GUESS (confidence: low)
    bool m_bD;                // +0x60
    // src: GUESS (confidence: low)
    int m_iE;                 // +0x64
    // src: GUESS (confidence: low)
    int m_iF;                 // +0x68
    // src: GUESS (confidence: low)
    int m_iG;                 // +0x6c
    // src: GUESS (confidence: low)
    int m_iH;                 // +0x70
    // src: GUESS (confidence: low)
    int m_iI;                 // +0x74

    ModEntry_004af340& operator=(const ModEntry_004af340& kOther);
};

// src: GUESS (confidence: low) [0x004af340]
ModEntry_004af340& ModEntry_004af340::operator=(const ModEntry_004af340& kOther)
{
    m_iA = kOther.m_iA;
    m_iB = kOther.m_iB;
    m_strA = kOther.m_strA;
    m_strB = kOther.m_strB;
    m_strC = kOther.m_strC;
    m_iC = kOther.m_iC;
    m_bD = kOther.m_bD;
    m_iE = kOther.m_iE;
    m_iF = kOther.m_iF;
    m_iG = kOther.m_iG;
    m_iH = kOther.m_iH;
    m_iI = kOther.m_iI;
    return *this;
}
