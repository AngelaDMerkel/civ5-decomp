// src: GUESS (confidence: low)
struct Range_004f8900 {
    int m_00;
    int m_04;
    int m_08;

    Range_004f8900() : m_04(0), m_08(0) { m_00 = 0; }
};

// src: GUESS (confidence: low)
struct RangeSet_004f8900 {
    int m_size;
    int m_04;
    bool m_08;
    Range_004f8900 m_first[5];
    int m_48;
    int m_4c;
    int m_50;
    int m_54;
    int m_58;
    int m_5c;
    Range_004f8900 m_second[4];

    RangeSet_004f8900();
};

// src: GUESS (confidence: low) [0x004f8900]
RangeSet_004f8900::RangeSet_004f8900()
    : m_size(8), m_04(0), m_08(false), m_48(0), m_4c(0), m_50(0), m_54(0), m_58(0), m_5c(0)
{
}
