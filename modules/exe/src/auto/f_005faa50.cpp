// c5d-cflags: -/arch:SSE2
// src: GUESS (confidence: low) [0x005faa50]
struct Vec2_005faa50 {
    float x;
    float y;
};

// src: GUESS (confidence: low) [0x005faa50]
struct Item_005faa50 {
    Item_005faa50& operator=(const Item_005faa50& o)
    {
        m_a = o.m_a;
        m_b = o.m_b;
        m_v.x = o.m_v.x;
        m_v.y = o.m_v.y;
        return *this;
    }
    int m_a;
    int m_b;
    Vec2_005faa50 m_v;
};

// Ten parallel slots with a byte count; RemoveAt shifts the later ones down.
// src: GUESS (confidence: low) [0x005faa50]
class SlotList_005faa50 {
public:
    void RemoveAt(unsigned int idx);

    // src: GUESS (confidence: low)
    Item_005faa50 m_aItems[10];
    // src: GUESS (confidence: low)
    int m_aA[10];
    // src: GUESS (confidence: low)
    int m_aB[10];
    // src: GUESS (confidence: low)
    unsigned char m_aC[10];
    // src: GUESS (confidence: low)
    unsigned char m_aD[10];
    // src: GUESS (confidence: low)
    unsigned char m_count;
};

// src: GUESS (confidence: low) [0x005faa50]
void SlotList_005faa50::RemoveAt(unsigned int idx)
{
    for (unsigned int i = idx + 1; i < m_count; ++i) {
        m_aA[i - 1] = m_aA[i];
        m_aB[i - 1] = m_aB[i];
        m_aC[i - 1] = m_aC[i];
        m_aD[i - 1] = m_aD[i];
        m_aItems[i - 1] = m_aItems[i];
    }
    --m_count;
}
