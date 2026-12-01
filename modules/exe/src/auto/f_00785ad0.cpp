// c5d-cflags: -/GL
// src: LIB
struct D3DXVECTOR3
{
    float x;
    float y;
    float z;
};

// src: LIB
struct D3DXMATRIX
{
    float _11, _12, _13, _14;
    float _21, _22, _23, _24;
    float _31, _32, _33, _34;
    float _41, _42, _43, _44;
};

extern "C" {
// src: LIB [0x0080e766]
D3DXMATRIX* __stdcall D3DXMatrixInverse(D3DXMATRIX* pOut, float* pDeterminant, const D3DXMATRIX* pM);
// src: LIB [0x0080e74e]
D3DXVECTOR3* __stdcall D3DXVec3TransformNormal(D3DXVECTOR3* pOut, const D3DXVECTOR3* pV, const D3DXMATRIX* pM);
}

// src: GUESS (confidence: low) [0x00b30fdc]
extern const D3DXVECTOR3 g_forward_00b30fdc;

// src: GUESS (confidence: low)
class UnkCamera_00785ad0
{
public:
    // Takes the view matrix: keeps the camera position (from its inverse) and
    // the view direction.
    // src: GUESS (confidence: medium) [0x00785ad0]
    void SetViewMatrix(const D3DXMATRIX* view);

    char m_pad0[0x8ac];
    // src: GUESS (confidence: low)
    bool m_valid;
    char m_pad8ad[3];
    // src: GUESS (confidence: low)
    D3DXVECTOR3 m_position;
    // src: GUESS (confidence: low)
    D3DXVECTOR3 m_direction;
};

void UnkCamera_00785ad0::SetViewMatrix(const D3DXMATRIX* view)
{
    D3DXMATRIX inverse;
    D3DXMatrixInverse(&inverse, 0, view);
    m_position.x = inverse._41;
    m_position.y = inverse._42;
    m_position.z = inverse._43;
    D3DXVec3TransformNormal(&m_direction, &g_forward_00b30fdc, view);
    m_valid = true;
}
