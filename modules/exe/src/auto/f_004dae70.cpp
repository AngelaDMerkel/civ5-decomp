// c5d-cflags: -/arch:SSE2 +/arch:SSE
// src: GUESS (confidence: low)
struct Block2C_004dae70
{
    int m_data[11];
};

// src: GUESS (confidence: low)
struct Block20_004dae70
{
    int m_data[8];
};

// src: GUESS (confidence: low)
struct Block40_004dae70
{
    int m_data[16];
};

// src: GUESS (confidence: low)
struct Settings_004dae70
{
    // src: GUESS (confidence: medium) [0x004dae70]
    Settings_004dae70& operator=(const Settings_004dae70& o);

    int m_00;
    int m_04;
    float m_08;
    float m_0C;
    float m_10;
    int m_14;
    int m_18;
    int m_1C;
    int m_20;
    int m_24;
    float m_28;
    float m_2C;
    float m_30;
    int m_34;
    int m_38;
    int m_3C;
    Block2C_004dae70 m_40;
    Block20_004dae70 m_6C;
    int m_8C;
    Block40_004dae70 m_90;
};

Settings_004dae70& Settings_004dae70::operator=(const Settings_004dae70& o)
{
    m_00 = o.m_00;
    m_04 = o.m_04;
    m_08 = o.m_08;
    m_0C = o.m_0C;
    m_10 = o.m_10;
    m_14 = o.m_14;
    m_18 = o.m_18;
    m_1C = o.m_1C;
    m_20 = o.m_20;
    m_24 = o.m_24;
    m_28 = o.m_28;
    m_2C = o.m_2C;
    m_30 = o.m_30;
    m_34 = o.m_34;
    m_38 = o.m_38;
    m_3C = o.m_3C;
    m_40 = o.m_40;
    m_6C = o.m_6C;
    m_8C = o.m_8C;
    m_90 = o.m_90;
    return *this;
}
