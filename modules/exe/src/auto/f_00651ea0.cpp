// src: SDK
struct D3DXMATRIX_00651ea0 {
    float m[4][4];
};

// src: SDK [0x0080e784]
extern "C" D3DXMATRIX_00651ea0* __stdcall D3DXMatrixOrthoOffCenterRH(D3DXMATRIX_00651ea0* pOut, float l, float r, float b, float t, float zn, float zf);

// src: GUESS (confidence: low) [0x00c1657c]
extern float g_fViewLeft_00651ea0;
// src: GUESS (confidence: low) [0x00c16588]
extern float g_fViewRight_00651ea0;
// src: GUESS (confidence: low) [0x00c16580]
extern float g_fViewBottom_00651ea0;
// src: GUESS (confidence: low) [0x00c1658c]
extern float g_fViewTop_00651ea0;
// src: GUESS (confidence: low)
extern D3DXMATRIX_00651ea0 g_kOverlayProjection_00651ea0;

// src: GUESS (confidence: low) [0x00651ea0]
void BuildOverlayProjection_00651ea0()
{
    D3DXMatrixOrthoOffCenterRH(&g_kOverlayProjection_00651ea0,
        g_fViewLeft_00651ea0 - 64.0f, g_fViewRight_00651ea0 + 64.0f,
        g_fViewBottom_00651ea0 - 64.0f, g_fViewTop_00651ea0 + 64.0f,
        -1.0f, 1.0f);
}
