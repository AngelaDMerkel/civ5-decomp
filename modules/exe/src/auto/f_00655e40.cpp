// c5d-cflags: -/arch:SSE2
// src: GUESS (confidence: low)
struct Payload_00655e40
{
    int m_v[25];
};

// src: GUESS (confidence: low)
struct UnitRecord_00655e40
{
    int m_id;                       // +0x00
    unsigned char m_b4;             // +0x04
    unsigned char m_b5;             // +0x05
    unsigned char m_b6;             // +0x06
    unsigned char m_b7;             // +0x07
    unsigned char m_b8;             // +0x08
    unsigned int m_kind : 4;        // +0x0c
    unsigned int m_state : 4;
    unsigned int m_flagA : 1;
    unsigned int m_flagB : 1;
    unsigned int m_flagC : 1;
    unsigned int m_level : 5;
    int m_owner;                    // +0x10
    float m_x;                      // +0x14
    float m_y;                      // +0x18
    float m_z;                      // +0x1c
    Payload_00655e40 m_payload;     // +0x20
    int m_i84;                      // +0x84
    int m_i88;                      // +0x88
    int m_i8c;                      // +0x8c

    UnitRecord_00655e40& operator=(const UnitRecord_00655e40& o);
};

// src: GUESS (confidence: low) [0x00655e40]
UnitRecord_00655e40& UnitRecord_00655e40::operator=(const UnitRecord_00655e40& o)
{
    m_id = o.m_id;
    m_b4 = o.m_b4;
    m_b5 = o.m_b5;
    m_b6 = o.m_b6;
    m_b7 = o.m_b7;
    m_b8 = o.m_b8;
    m_kind = o.m_kind;
    m_state = o.m_state;
    m_flagA = o.m_flagA;
    m_flagB = o.m_flagB;
    m_flagC = o.m_flagC;
    m_level = o.m_level;
    m_owner = o.m_owner;
    m_x = o.m_x;
    m_y = o.m_y;
    m_z = o.m_z;
    m_payload = o.m_payload;
    m_i84 = o.m_i84;
    m_i88 = o.m_i88;
    m_i8c = o.m_i8c;
    return *this;
}
