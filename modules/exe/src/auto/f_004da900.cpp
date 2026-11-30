// c5d-cflags: -/arch:SSE2 -/GL
// src: SDK
struct D3DXMATRIX_004da900 {
    float m[4][4];
};

// src: SDK [0x0080e73c]
extern "C" D3DXMATRIX_004da900* __stdcall D3DXMatrixMultiply(D3DXMATRIX_004da900* pOut, const D3DXMATRIX_004da900* pM1, const D3DXMATRIX_004da900* pM2);
// src: SDK [0x0080e772]
extern "C" D3DXMATRIX_004da900* __stdcall D3DXMatrixScaling(D3DXMATRIX_004da900* pOut, float sx, float sy, float sz);

// src: GUESS (confidence: low)
struct Transform_004da900
{
    D3DXMATRIX_004da900 m_kLocal;
    D3DXMATRIX_004da900 m_kWorld;
};

// src: GUESS (confidence: low)
class Scaler_004da900
{
public:
    // src: GUESS (confidence: low) [0x004da900]
    void Apply(Transform_004da900* t, int unused);

    float m_fScale;
};

void Scaler_004da900::Apply(Transform_004da900* t, int unused)
{
    D3DXMATRIX_004da900 scale;
    D3DXMATRIX_004da900 result;
    float s = m_fScale;
    D3DXMatrixScaling(&scale, s, s, s);
    D3DXMatrixMultiply(&result, &scale, &t->m_kLocal);
    t->m_kWorld = result;
}
