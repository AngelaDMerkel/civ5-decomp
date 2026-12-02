// c5d-cflags: -/GL -/arch:SSE2 +/arch:SSE
#include <algorithm>

// src: LIB
struct D3DXVECTOR4
{
    float x;
    float y;
    float z;
    float w;
};

// src: GUESS (confidence: low)
struct Matrix44_0050cf50
{
    float m[4][4];
};

// src: GUESS (confidence: low) [0x00c165e0]
extern Matrix44_0050cf50 g_viewProj_0050cf50;

extern "C" {
// src: LIB [0x0080e742]
D3DXVECTOR4* __stdcall D3DXVec4Transform(D3DXVECTOR4* pOut, const D3DXVECTOR4* pV, const Matrix44_0050cf50* pM);
}

// src: GUESS (confidence: low)
struct DepthSortItem_00596360
{
    // src: GUESS (confidence: low)
    D3DXVECTOR4 m_position;
    int m_data[3];
};

// src: GUESS (confidence: low)
struct DepthSortGreater_00596360
{
    bool operator()(const DepthSortItem_00596360& a, const DepthSortItem_00596360& b) const
    {
        D3DXVECTOR4 ta;
        D3DXVECTOR4 tb;
        D3DXVec4Transform(&ta, &a.m_position, &g_viewProj_0050cf50);
        D3DXVec4Transform(&tb, &b.m_position, &g_viewProj_0050cf50);
        return ta.y > tb.y;
    }
};

// std::_Push_heap over DepthSortItem_00596360, emitted on its own.
template void std::_Push_heap<DepthSortItem_00596360*, int, DepthSortItem_00596360, DepthSortGreater_00596360>(
    DepthSortItem_00596360*, int, int, DepthSortItem_00596360, DepthSortGreater_00596360);
