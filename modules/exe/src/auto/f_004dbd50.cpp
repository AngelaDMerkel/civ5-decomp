// c5d-cflags: -/GL
// src: GUESS (confidence: low)
struct Matrix44_004dbd50
{
    float m[4][4];
};

// Same order as D3DXMatrixIdentity.
// src: GUESS (confidence: high)
inline Matrix44_004dbd50* MatrixIdentity_004dbd50(Matrix44_004dbd50* pOut)
{
    pOut->m[0][1] = pOut->m[0][2] = pOut->m[0][3] =
    pOut->m[1][0] = pOut->m[1][2] = pOut->m[1][3] =
    pOut->m[2][0] = pOut->m[2][1] = pOut->m[2][3] =
    pOut->m[3][0] = pOut->m[3][1] = pOut->m[3][2] = 0.0f;
    pOut->m[0][0] = pOut->m[1][1] = pOut->m[2][2] = pOut->m[3][3] = 1.0f;
    return pOut;
}

// src: GUESS (confidence: low)
struct BoneEntry_004dbd50
{
    char m_pad0[0x50];
    // src: GUESS (confidence: low)
    Matrix44_004dbd50 m_transform;   // +0x50
    char m_pad90[0xb0 - 0x90];
};

// src: GUESS (confidence: low)
struct BoneSet_004dbd50
{
    int m_00;
    int m_04;
    // src: GUESS (confidence: low)
    BoneEntry_004dbd50* m_entries;   // +0x08
};

// Returns a bone's transform, or identity when there is no bone set.
// src: GUESS (confidence: low)
Matrix44_004dbd50 __cdecl GetBoneTransform_004dbd50(const BoneSet_004dbd50* bones, int index)
{
    if (bones)
        return bones->m_entries[index].m_transform;
    Matrix44_004dbd50 identity;
    MatrixIdentity_004dbd50(&identity);
    return identity;
}
