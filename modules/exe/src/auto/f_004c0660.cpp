#include <string.h>

// src: LIB
struct D3DXVECTOR3
{
    D3DXVECTOR3() : x(0.0f), y(0.0f), z(0.0f) {}
    D3DXVECTOR3(const D3DXVECTOR3& v) : x(v.x), y(v.y), z(v.z) {}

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
// src: LIB [0x0080e74e]
D3DXVECTOR3* __stdcall D3DXVec3TransformNormal(D3DXVECTOR3* pOut, const D3DXVECTOR3* pV, const D3DXMATRIX* pM);
// src: LIB [0x0080e748]
D3DXVECTOR3* __stdcall D3DXVec3Normalize(D3DXVECTOR3* pOut, const D3DXVECTOR3* pV);
}

// src: GUESS (confidence: low)
class DirectionalLight_004c0660
{
public:
    DirectionalLight_004c0660(const D3DXVECTOR3& direction, const D3DXVECTOR3& position, const D3DXMATRIX& transform,
                              char type, bool enabled);

    // src: GUESS (confidence: low)
    D3DXVECTOR3 m_cache[4];      // +0x00
    // src: GUESS (confidence: low)
    D3DXVECTOR3 m_position;      // +0x30
    // src: GUESS (confidence: low)
    D3DXVECTOR3 m_direction;     // +0x3c
    // src: GUESS (confidence: low)
    D3DXMATRIX m_transform;      // +0x48
    // src: GUESS (confidence: low)
    int m_enabled;               // +0x88
    // src: GUESS (confidence: low)
    char m_type;                 // +0x8c
};

// src: GUESS (confidence: low)
DirectionalLight_004c0660::DirectionalLight_004c0660(const D3DXVECTOR3& direction, const D3DXVECTOR3& position,
                                                     const D3DXMATRIX& transform, char type, bool enabled)
    : m_position(position), m_direction(direction), m_transform(transform), m_enabled(enabled ? 1 : 0), m_type(type)
{
    memset(m_cache, 0, sizeof(m_cache));
    D3DXVec3TransformNormal(&m_direction, &m_direction, &m_transform);
    D3DXVec3Normalize(&m_direction, &m_direction);
}
