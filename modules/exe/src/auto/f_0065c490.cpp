// src: GUESS (confidence: low)
struct PackedSettings_0065c490 {
    int m_00;
    bool m_04;
    bool m_05;
    bool m_06;
    bool m_07;
    unsigned int m_lo : 4;
    unsigned int m_hi : 4;
    unsigned int m_flag : 1;
    int m_0c;

    PackedSettings_0065c490& operator=(const PackedSettings_0065c490& other);
};

// src: GUESS (confidence: medium) [0x0065c490]
PackedSettings_0065c490& PackedSettings_0065c490::operator=(const PackedSettings_0065c490& other)
{
    m_00 = other.m_00;
    m_04 = other.m_04;
    m_05 = other.m_05;
    m_06 = other.m_06;
    m_07 = other.m_07;
    m_lo = other.m_lo;
    m_hi = other.m_hi;
    m_flag = other.m_flag;
    m_0c = other.m_0c;
    return *this;
}
