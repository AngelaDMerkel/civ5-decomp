// c5d-cflags: -/GL
// src: SDK
struct D3DXMATRIX_00653df0 {
    float m[4][4];
};

// src: SDK [0x0080e73c]
extern "C" D3DXMATRIX_00653df0* __stdcall D3DXMatrixMultiply(D3DXMATRIX_00653df0* pOut, const D3DXMATRIX_00653df0* pM1, const D3DXMATRIX_00653df0* pM2);

// src: GUESS (confidence: low)
struct Bone_00653df0 {
    // src: GUESS (confidence: low)
    D3DXMATRIX_00653df0 m_kTransform;  // +0x00
    unsigned char m_pad40[0xc4 - 0x40];
};

// src: GUESS (confidence: low)
struct Skeleton_00653df0 {
    unsigned char m_pad0[0x84];
    // src: GUESS (confidence: low)
    Bone_00653df0 m_akBones[15];       // +0x84
    unsigned char m_padC00[0xc50 - 0xc00];
    // src: GUESS (confidence: low)
    unsigned int m_uiNumBones;         // +0xc50
};

// src: GUESS (confidence: low) [0x00653df0]
void __stdcall TransformBones_00653df0(Skeleton_00653df0* pSkeleton, const D3DXMATRIX_00653df0* pMatrix)
{
    for (unsigned int i = 0; i < pSkeleton->m_uiNumBones; ++i)
    {
        D3DXMATRIX_00653df0 kResult;
        D3DXMatrixMultiply(&kResult, &pSkeleton->m_akBones[i].m_kTransform, pMatrix);
        pSkeleton->m_akBones[i].m_kTransform = kResult;
    }
}
