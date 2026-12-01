// src: GUESS (confidence: low)
struct Vec2_005fa9a0
{
    Vec2_005fa9a0() {}
    Vec2_005fa9a0(float x_, float y_) : x(x_), y(y_) {}
    void Set(float x_, float y_)
    {
        x = x_;
        y = y_;
    }

    float x;
    float y;
};

// src: GUESS (confidence: low)
struct Slot_005fa9a0
{
    Vec2_005fa9a0 m_offset;
    Vec2_005fa9a0 m_scale;
};

// src: GUESS (confidence: low)
class SlotList_005fa9a0
{
public:
    // src: GUESS (confidence: low) [0x005fa9a0]
    void Add(int a, int b, unsigned char c, unsigned char d);

    Slot_005fa9a0 m_slots[10];   // +0x00
    int m_a[10];                 // +0xa0
    int m_b[10];                 // +0xc8
    unsigned char m_c[10];       // +0xf0
    unsigned char m_d[10];       // +0xfa
    unsigned char m_count;       // +0x104
};

void SlotList_005fa9a0::Add(int a, int b, unsigned char c, unsigned char d)
{
    if (m_count >= 10)
        return;
    m_a[m_count] = a;
    m_b[m_count] = b;
    m_c[m_count] = c;
    m_d[m_count] = d;
    m_slots[m_count].m_offset = Vec2_005fa9a0(0.0f, 0.0f);
    m_slots[m_count].m_scale.Set(1.0f, 0.0f);
    ++m_count;
}
