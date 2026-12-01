// src: GUESS (confidence: low)
struct Matrix44_006640f0
{
    float m[4][4];
};

// Sets the matrix to identity, in the same order as D3DXMatrixIdentity.
// src: GUESS (confidence: high) [0x006640f0]
Matrix44_006640f0* MatrixIdentity_006640f0(Matrix44_006640f0* pOut)
{
    pOut->m[0][1] = pOut->m[0][2] = pOut->m[0][3] =
    pOut->m[1][0] = pOut->m[1][2] = pOut->m[1][3] =
    pOut->m[2][0] = pOut->m[2][1] = pOut->m[2][3] =
    pOut->m[3][0] = pOut->m[3][1] = pOut->m[3][2] = 0.0f;
    pOut->m[0][0] = pOut->m[1][1] = pOut->m[2][2] = pOut->m[3][3] = 1.0f;
    return pOut;
}
