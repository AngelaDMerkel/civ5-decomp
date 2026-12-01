// src: GUESS (confidence: low)
struct UnkParams_00585830
{
    UnkParams_00585830& operator=(const UnkParams_00585830& other);

    float m_00[9];
    char m_pad24[0x0c];
    float m_30;
    char m_pad34[0x0c];
    float m_40;
    char m_pad44[0x0c];
    float m_50;
    char m_pad54[0x0c];
    float m_60;
    char m_pad64[0x0c];
    float m_70;
};

// src: GUESS (confidence: low) [0x00585830]
UnkParams_00585830& UnkParams_00585830::operator=(const UnkParams_00585830& other)
{
    for (int i = 0; i < 9; i++)
        m_00[i] = other.m_00[i];
    m_30 = other.m_30;
    m_40 = other.m_40;
    m_50 = other.m_50;
    m_60 = other.m_60;
    m_70 = other.m_70;
    return *this;
}
