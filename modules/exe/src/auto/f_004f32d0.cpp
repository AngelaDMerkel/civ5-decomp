// A 64-byte block (four rows of four floats).
// src: GUESS (confidence: low)
struct Block64_004f32d0 {
    float m_af[16];
};

// src: GUESS (confidence: low)
struct Unk_004f32d0 {
    // src: GUESS 0x004f32d0 (confidence: medium)
    Unk_004f32d0& operator=(const Unk_004f32d0& kOther);

    Block64_004f32d0 m_kFirst;    // +0x00
    Block64_004f32d0 m_kSecond;   // +0x40
    int m_aiValues[7];            // +0x80
};

Unk_004f32d0& Unk_004f32d0::operator=(const Unk_004f32d0& kOther)
{
    m_kFirst = kOther.m_kFirst;
    m_kSecond = kOther.m_kSecond;
    for (int i = 0; i < 7; ++i) {
        m_aiValues[i] = kOther.m_aiValues[i];
    }
    return *this;
}
