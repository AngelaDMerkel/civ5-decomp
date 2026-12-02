// src: GUESS (confidence: low)
struct Matrix44_006c54f0
{
    float m[4][4];
};

// Same order as D3DXMatrixIdentity.
// src: GUESS (confidence: high)
inline Matrix44_006c54f0* MatrixIdentity_006c54f0(Matrix44_006c54f0* pOut)
{
    pOut->m[0][1] = pOut->m[0][2] = pOut->m[0][3] =
    pOut->m[1][0] = pOut->m[1][2] = pOut->m[1][3] =
    pOut->m[2][0] = pOut->m[2][1] = pOut->m[2][3] =
    pOut->m[3][0] = pOut->m[3][1] = pOut->m[3][2] = 0.0f;
    pOut->m[0][0] = pOut->m[1][1] = pOut->m[2][2] = pOut->m[3][3] = 1.0f;
    return pOut;
}

// src: GUESS (confidence: low)
struct GlobalState_0055bbf0
{
    char m_pad0[0x644];
    // src: GUESS (confidence: low)
    int m_screenWidth;    // +0x644
    // src: GUESS (confidence: low)
    int m_screenHeight;   // +0x648
};

// src: GUESS (confidence: low) [0x02c5941c]
extern GlobalState_0055bbf0* g_pState_0055bbf0;

// src: GUESS (confidence: low)
struct ViewSettings_006c54f0
{
    int m_x;                       // +0x00
    int m_y;                       // +0x04
    int m_width;                   // +0x08
    int m_height;                  // +0x0c
    float m_minDepth;              // +0x10
    float m_maxDepth;              // +0x14
    Matrix44_006c54f0 m_transform; // +0x18
};

// src: GUESS (confidence: low) [0x02c627c8]
extern ViewSettings_006c54f0 g_viewSettings_02c627c8;

// Resets the full-screen view: origin, screen size, depth range 0..1, identity transform.
// src: GUESS (confidence: low)
void __cdecl ResetViewSettings_006c54f0()
{
    g_viewSettings_02c627c8.m_x = 0;
    g_viewSettings_02c627c8.m_y = 0;
    MatrixIdentity_006c54f0(&g_viewSettings_02c627c8.m_transform);
    g_viewSettings_02c627c8.m_width = g_pState_0055bbf0->m_screenWidth;
    g_viewSettings_02c627c8.m_height = g_pState_0055bbf0->m_screenHeight;
    g_viewSettings_02c627c8.m_minDepth = 0.0f;
    g_viewSettings_02c627c8.m_maxDepth = 1.0f;
}
