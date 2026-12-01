// src: GUESS (confidence: low)
struct Matrix44_0050cf50
{
    float m[4][4];
};

// src: GUESS (confidence: low)
struct Vec2_0050cf50
{
    float x;
    float y;
};

// src: GUESS (confidence: low)
struct Vec3_0050cf50
{
    float x;
    float y;
    float z;
};

// src: GUESS (confidence: low) [0x00c165e0]
extern Matrix44_0050cf50 g_viewProj_0050cf50;

// src: GUESS (confidence: low)
class Projector_0050cf50
{
public:
    // src: GUESS (confidence: low) [0x0050cf50]
    Vec2_0050cf50* Project(Vec2_0050cf50* out, const Vec3_0050cf50* in);

    char m_pad00[0xa8];
    float m_scaleX;   // +0xa8
    float m_scaleY;   // +0xac
    char m_padb0[4];
    float m_offsetX;  // +0xb4
    float m_offsetY;  // +0xb8
};

Vec2_0050cf50* Projector_0050cf50::Project(Vec2_0050cf50* out, const Vec3_0050cf50* in)
{
    out->x = in->x * g_viewProj_0050cf50.m[0][0] + in->y * g_viewProj_0050cf50.m[1][0] + in->z * g_viewProj_0050cf50.m[2][0] + g_viewProj_0050cf50.m[3][0];
    out->y = in->x * g_viewProj_0050cf50.m[0][1] + in->y * g_viewProj_0050cf50.m[1][1] + in->z * g_viewProj_0050cf50.m[2][1] + g_viewProj_0050cf50.m[3][1];
    out->x = m_scaleX * out->x - m_offsetX;
    out->y = m_scaleY * out->y - m_offsetY;
    return out;
}
