// src: GUESS (confidence: low)
struct Int3_006357c0
{
    Int3_006357c0(int ix, int iy, int iz) : x(ix), y(iy), z(iz) {}
    Int3_006357c0(const Int3_006357c0& o) : x(o.x), y(o.y), z(o.z) {}

    int x;
    int y;
    int z;
};

// src: GUESS (confidence: low)
struct Placement_006357c0
{
    Placement_006357c0(int a, int b, const Int3_006357c0& pos) : m_iA(a), m_iB(b), m_kPos(pos) {}

    int m_iA;
    int m_iB;
    Int3_006357c0 m_kPos;
};

// src: GUESS (confidence: low) [0x006357c0]
Placement_006357c0 __stdcall MakePlacement_006357c0(int a, int b, const Int3_006357c0* pos)
{
    if (a == -1 || b == -1) {
        return Placement_006357c0(-1, -1, Int3_006357c0(0, 0, 0));
    }
    return Placement_006357c0(a, b, *pos);
}
