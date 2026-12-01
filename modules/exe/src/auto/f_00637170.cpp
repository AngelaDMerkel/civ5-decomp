// c5d-cflags: -/arch:SSE2 +/arch:SSE
// src: GUESS (confidence: low)
struct Vec3_00637170
{
    float x;
    float y;
    float z;

    bool operator==(const Vec3_00637170& o) const { return x == o.x && y == o.y && z == o.z; }
};

// src: GUESS (confidence: low)
struct UnkNode_00637170
{
    char m_pad0[0x10];
    // src: GUESS (confidence: low)
    Vec3_00637170 m_position;
    char m_pad1c[0x98 - 0x1c];
    unsigned int m_flags98_0 : 15;
    // src: GUESS (confidence: low)
    unsigned int m_keepHeight : 1;

    bool KeepsHeight() const { return m_keepHeight; }
};

// src: GUESS (confidence: medium) [0x00637170]
void __stdcall SetPosition_00637170(UnkNode_00637170* node, const Vec3_00637170* position)
{
    if (!(node->m_position == *position))
    {
        node->m_position = *position;
        if (!node->KeepsHeight())
            node->m_position.z = 0.0f;
    }
}
