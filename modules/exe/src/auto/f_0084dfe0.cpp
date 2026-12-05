// c5d-cflags: -/GL
// src: GUESS (confidence: low)
struct Matrix44_0084dfe0
{
    float m[4][4];
};

// Same order as D3DXMatrixIdentity.
// src: GUESS (confidence: high)
inline Matrix44_0084dfe0* MatrixIdentity_0084dfe0(Matrix44_0084dfe0* pOut)
{
    pOut->m[0][1] = pOut->m[0][2] = pOut->m[0][3] =
    pOut->m[1][0] = pOut->m[1][2] = pOut->m[1][3] =
    pOut->m[2][0] = pOut->m[2][1] = pOut->m[2][3] =
    pOut->m[3][0] = pOut->m[3][1] = pOut->m[3][2] = 0.0f;
    pOut->m[0][0] = pOut->m[1][1] = pOut->m[2][2] = pOut->m[3][3] = 1.0f;
    return pOut;
}

// src: GUESS (confidence: low)
struct BoneEntry_0084dfe0
{
    char m_pad0[0x50];
    // src: GUESS (confidence: low)
    Matrix44_0084dfe0 m_transform;   // +0x50
    char m_pad90[0xb0 - 0x90];
};

// src: GUESS (confidence: low)
struct BoneSet_0084dfe0
{
    int m_00;
    int m_04;
    // src: GUESS (confidence: low)
    BoneEntry_0084dfe0* m_entries;   // +0x08
};

// src: GUESS (confidence: low)
struct Skeleton_0084dfe0
{
    char m_pad00[0x88];
    // src: GUESS (confidence: low)
    BoneSet_0084dfe0* m_bones;   // +0x88

    Matrix44_0084dfe0 GetBoneTransform(int index) const;
};

// Returns a bone's transform, or identity when there is no bone set.
// src: GUESS 0x0084dfe0 (confidence: low)
Matrix44_0084dfe0 Skeleton_0084dfe0::GetBoneTransform(int index) const
{
    if (m_bones)
        return m_bones->m_entries[index].m_transform;
    Matrix44_0084dfe0 identity;
    MatrixIdentity_0084dfe0(&identity);
    return identity;
}
