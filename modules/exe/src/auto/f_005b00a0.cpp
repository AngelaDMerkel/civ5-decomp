// c5d-cflags: -/arch:SSE2
// src: GUESS (confidence: low)
struct Matrix_005b00a0
{
    float m[16];
};

// src: GUESS (confidence: low)
struct ViewState_005b00a0
{
    int m_id;                   // +0x00
    Matrix_005b00a0 m_view;     // +0x04
    Matrix_005b00a0 m_proj;     // +0x44
    float m_near;               // +0x84
    float m_far;                // +0x88
    int m_i8c;
    int m_i90;
    int m_i94;
    int m_i98;
    int m_i9c;
    int m_ia0;
    int m_ia4;
    float m_fa8;
    float m_fac;
    int m_ib0;
    float m_fb4;
    float m_fb8;
    int m_ibc;

    ViewState_005b00a0& operator=(const ViewState_005b00a0& o);
};

// src: GUESS (confidence: low) [0x005b00a0]
ViewState_005b00a0& ViewState_005b00a0::operator=(const ViewState_005b00a0& o)
{
    m_id = o.m_id;
    m_view = o.m_view;
    m_proj = o.m_proj;
    m_near = o.m_near;
    m_far = o.m_far;
    m_i8c = o.m_i8c;
    m_i90 = o.m_i90;
    m_i94 = o.m_i94;
    m_i98 = o.m_i98;
    m_i9c = o.m_i9c;
    m_ia0 = o.m_ia0;
    m_ia4 = o.m_ia4;
    m_fa8 = o.m_fa8;
    m_fac = o.m_fac;
    m_ib0 = o.m_ib0;
    m_fb4 = o.m_fb4;
    m_fb8 = o.m_fb8;
    m_ibc = o.m_ibc;
    return *this;
}
