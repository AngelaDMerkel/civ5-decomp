// c5d-cflags: -/arch:SSE2 +/arch:SSE
// src: GUESS (confidence: low)
struct PlotInfo_00639470
{
    int m_x;
    int m_y;
    int m_08;
    int m_0C;
    int m_10;

    bool IsValid() const { return m_x != -1 && m_y != -1; }
};

// src: GUESS (confidence: low)
struct Coord_00639470
{
    int m_x;
    int m_y;

    bool operator==(const Coord_00639470& o) const { return m_y == o.m_y && m_x == o.m_x; }
};

// src: GUESS (confidence: low)
class Cache_00639470
{
public:
    // src: GUESS (confidence: low) [0x00639470]
    bool Lookup(const Coord_00639470* key, PlotInfo_00639470* out);

    char m_pad000[0x278];
    Coord_00639470 m_keyA;              // +0x278
    PlotInfo_00639470 m_infoB;   // +0x280
    char m_pad294[0x2fd8 - 0x294];
    Coord_00639470 m_keyB;              // +0x2fd8
    PlotInfo_00639470 m_infoA;   // +0x2fe0
};

bool Cache_00639470::Lookup(const Coord_00639470* key, PlotInfo_00639470* out)
{
    if (*key == m_keyA)
    {
        *out = m_infoA;
        return out->IsValid();
    }
    if (*key == m_keyB)
    {
        *out = m_infoB;
        return out->IsValid();
    }
    return false;
}
