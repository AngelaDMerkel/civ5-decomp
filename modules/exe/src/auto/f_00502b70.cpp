// src: GUESS (confidence: low)
struct ColorRGBA8_00502b70 {
    unsigned char m_b;
    unsigned char m_g;
    unsigned char m_r;
    unsigned char m_a;
};

// src: GUESS (confidence: low)
struct ColorParam_00502b70 {
    float m_a;
    float m_r;
    float m_g;
    float m_b;
    int m_id;

    ColorParam_00502b70(int id, const ColorRGBA8_00502b70& color);
};

// src: GUESS (confidence: low) [0x00502b70]
ColorParam_00502b70::ColorParam_00502b70(int id, const ColorRGBA8_00502b70& color)
{
    m_id = id;
    unsigned int r = color.m_r;
    unsigned int g = color.m_g;
    unsigned int b = color.m_b;
    m_a = color.m_a * (1.0f / 255.0f);
    m_r = r * (1.0f / 255.0f);
    m_g = g * (1.0f / 255.0f);
    m_b = b * (1.0f / 255.0f);
}
