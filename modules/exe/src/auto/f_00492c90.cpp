// src: GUESS (confidence: low)
class Unk_00492c90 {
public:
    // Returns one of six counters by index (0 for anything else).
    // src: GUESS 0x00492c90 (confidence: low)
    int GetValue(int iIndex) const;

private:
    char m_pad00[0xb8];
    int m_iValue4;   // +0xb8
    int m_iValue0;   // +0xbc
    int m_iValue1;   // +0xc0
    int m_iValue2;   // +0xc4
    int m_iValue3;   // +0xc8
    int m_iValue5;   // +0xcc
};

int Unk_00492c90::GetValue(int iIndex) const
{
    switch (iIndex) {
    case 0: return m_iValue0;
    case 1: return m_iValue1;
    case 2: return m_iValue2;
    case 3: return m_iValue3;
    case 4: return m_iValue4;
    case 5: return m_iValue5;
    }
    return 0;
}
