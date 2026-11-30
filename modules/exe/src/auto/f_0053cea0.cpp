// Stores two triples (copied as plain words) at +0xff38.

// src: GUESS (confidence: low)
struct Vec3_0053cea0
{
    int x;
    int y;
    int z;
};

// src: GUESS (confidence: low)
class Owner_0053cea0
{
public:
    // src: GUESS (confidence: low) [0x0053cea0]
    void SetVectors(const Vec3_0053cea0& a, const Vec3_0053cea0& b);

    char m_pad0000[0xff38];
    // src: GUESS (confidence: low)
    Vec3_0053cea0 m_a;   // +0xff38
    // src: GUESS (confidence: low)
    Vec3_0053cea0 m_b;   // +0xff44
};

void Owner_0053cea0::SetVectors(const Vec3_0053cea0& a, const Vec3_0053cea0& b)
{
    m_a.x = a.x;
    m_a.y = a.y;
    m_a.z = a.z;
    m_b.x = b.x;
    m_b.y = b.y;
    m_b.z = b.z;
}
