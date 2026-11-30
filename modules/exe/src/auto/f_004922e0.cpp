// Steps a three-word mixing generator forward a number of times.

// src: GUESS (confidence: low) [0x004922e0]
class Unk_0093e510 {
public:
    // src: GUESS (confidence: low) [0x004922e0]
    virtual void Advance(unsigned int uSteps);

    char m_pad4[0xc];
    unsigned int m_uX;
    unsigned int m_uY;
    unsigned int m_uZ;
};

void Unk_0093e510::Advance(unsigned int uSteps) {
    while (uSteps--) {
        m_uX = m_uY + m_uZ + uSteps;
        m_uY = m_uX + m_uZ;
        m_uZ = m_uX * m_uY;
    }
}
