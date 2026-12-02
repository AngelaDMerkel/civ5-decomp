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
    float m[4][4];
};

extern "C" {
// src: LIB [0x0080e766]
D3DXMATRIX* __stdcall D3DXMatrixInverse(D3DXMATRIX* pOut, float* pDeterminant, const D3DXMATRIX* pM);
// src: LIB [0x0080e7ba]
D3DXVECTOR3* __stdcall D3DXVec3TransformCoord(D3DXVECTOR3* pOut, const D3DXVECTOR3* pV, const D3DXMATRIX* pM);
}

// Unprojects the four screen corners (on the near plane) through the inverse of
// the given view-projection matrix.
// src: GUESS (confidence: medium)
void __stdcall GetScreenCorners_0057c6c0(D3DXVECTOR3* corners, const D3DXMATRIX* viewProj)
{
    D3DXMATRIX inverse;
    D3DXMatrixInverse(&inverse, 0, viewProj);
    D3DXVECTOR3 screen[4] = {
        { -1.0f, 1.0f, 0.0f },
        { 1.0f, 1.0f, 0.0f },
        { 1.0f, -1.0f, 0.0f },
        { -1.0f, -1.0f, 0.0f },
    };
    D3DXVec3TransformCoord(&corners[0], &screen[0], &inverse);
    D3DXVec3TransformCoord(&corners[1], &screen[1], &inverse);
    D3DXVec3TransformCoord(&corners[2], &screen[2], &inverse);
    D3DXVec3TransformCoord(&corners[3], &screen[3], &inverse);
}
