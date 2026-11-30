// src: GUESS (confidence: low)
struct BlockSettings_005314f0 {
    char m_0000[0x1aac];
    int m_1aac;
    char m_1ab0[0x2404 - 0x1ab0];
    int m_2404;
    int m_2408;
    int m_240c;
    int m_2410;
    int m_2414;
    int m_2418;
    int m_241c;
    float m_2420;

    void Set(int a, int b, int c, int d, int e, int f, float g, int h, int i);
};

// src: GUESS (confidence: low) [0x005314f0]
void BlockSettings_005314f0::Set(int a, int b, int c, int d, int e, int f, float g, int h, int i)
{
    m_2404 = a;
    m_2408 = b;
    m_240c = c;
    m_2410 = d;
    m_2414 = f;
    m_2418 = h;
    m_2420 = g;
    m_241c = i;
    m_1aac = e;
}
