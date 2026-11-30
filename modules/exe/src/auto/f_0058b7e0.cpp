// Adds a value to a fixed 21-slot set unless it is already there or full.

// src: GUESS (confidence: low) [0x0058b7e0]
class Set_0058b7e0 {
public:
    char m_pad0[0x68];
    // src: GUESS (confidence: medium) [0x0058b7e0]
    int m_iCount;
    // src: GUESS (confidence: medium) [0x0058b7e0]
    int m_aiValues[21];

    // src: GUESS (confidence: medium) [0x0058b7e0]
    void AddUnique(int iValue);
};

void Set_0058b7e0::AddUnique(int iValue) {
    int i = m_iCount;
    while (i != 0) {
        if (m_aiValues[--i] == iValue) {
            return;
        }
    }
    if (m_iCount != 21) {
        m_aiValues[m_iCount] = iValue;
        ++m_iCount;
    }
}
