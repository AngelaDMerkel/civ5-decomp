// src: GUESS (confidence: medium) [0x0091c270]
struct Vec3_0091c270
{
    float m_v[3];
};

struct Dst_0091c270
{
    int m_pad00;
    Vec3_0091c270 m_vec;
};

struct Holder_0091c270
{
    int m_pad00;
    Dst_0091c270* m_pDst;
};

// src: GUESS (confidence: medium) [0x0091c270]
void SwizzleMulAdd_0091c270(Holder_0091c270* h, int unused, const Vec3_0091c270* scale, const Vec3_0091c270* offset, const int* swizzle)
{
    Dst_0091c270* dst = h->m_pDst;
    float tmp[16];
    *reinterpret_cast<Vec3_0091c270*>(tmp) = dst->m_vec;
    dst->m_vec.m_v[0] = tmp[swizzle[0]] * scale->m_v[0] + offset->m_v[0];
    dst->m_vec.m_v[1] = tmp[swizzle[1]] * scale->m_v[1] + offset->m_v[1];
    dst->m_vec.m_v[2] = tmp[swizzle[2]] * scale->m_v[2] + offset->m_v[2];
}
