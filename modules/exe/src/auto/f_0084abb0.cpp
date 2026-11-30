// c5d-cflags: -/GL
// Builds a right-handed look-at view and stores its inverse (the camera's world matrix).

// src: SDK [0x0084abb0]
struct D3DXVECTOR3 {
    float x, y, z;
};

// src: SDK [0x0084abb0]
struct D3DXMATRIX {
    float m[4][4];
};

// src: SDK [0x0080e790]
extern "C" D3DXMATRIX* __stdcall D3DXMatrixLookAtRH(D3DXMATRIX* pOut, const D3DXVECTOR3* pEye,
                                                    const D3DXVECTOR3* pAt, const D3DXVECTOR3* pUp);
// src: SDK [0x0080e766]
extern "C" D3DXMATRIX* __stdcall D3DXMatrixInverse(D3DXMATRIX* pOut, float* pDeterminant,
                                                   const D3DXMATRIX* pM);

// src: GUESS (confidence: low) [0x0084abb0]
class Camera_0084abb0 {
public:
    char m_pad0[0x30];
    // src: GUESS (confidence: medium) [0x0084abb0]
    D3DXMATRIX m_mWorld;

    // src: GUESS (confidence: medium) [0x0084abb0]
    void SetLookAt(const D3DXVECTOR3* pEye, const D3DXVECTOR3* pAt, const D3DXVECTOR3* pUp);
};

void Camera_0084abb0::SetLookAt(const D3DXVECTOR3* pEye, const D3DXVECTOR3* pAt, const D3DXVECTOR3* pUp) {
    D3DXMATRIX mView;
    D3DXMatrixLookAtRH(&mView, pEye, pAt, pUp);
    D3DXMatrixInverse(&m_mWorld, 0, &mView);
}
