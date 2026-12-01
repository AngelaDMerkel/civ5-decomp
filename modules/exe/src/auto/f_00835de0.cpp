#include <string.h>

// src: SDK (D3D11)
struct ID3D11Resource;

// src: SDK (D3D11_MAPPED_SUBRESOURCE)
struct MappedSubresource_00835de0
{
    void* pData;
    unsigned int RowPitch;
    unsigned int DepthPitch;
};

// src: SDK (D3D11)
struct ID3D11DeviceContext {
    virtual void __stdcall Slot00() = 0; virtual void __stdcall Slot01() = 0;
    virtual void __stdcall Slot02() = 0; virtual void __stdcall Slot03() = 0;
    virtual void __stdcall Slot04() = 0; virtual void __stdcall Slot05() = 0;
    virtual void __stdcall Slot06() = 0; virtual void __stdcall Slot07() = 0;
    virtual void __stdcall Slot08() = 0; virtual void __stdcall Slot09() = 0;
    virtual void __stdcall Slot10() = 0; virtual void __stdcall Slot11() = 0;
    virtual void __stdcall Slot12() = 0; virtual void __stdcall Slot13() = 0;
    // src: SDK
    virtual long __stdcall Map(ID3D11Resource* resource, unsigned int subresource, int mapType,
                               unsigned int mapFlags, MappedSubresource_00835de0* mapped) = 0;
    // src: SDK
    virtual void __stdcall Unmap(ID3D11Resource* resource, unsigned int subresource) = 0;
};

// src: GUESS (confidence: medium) [0x02ea1444]
extern ID3D11DeviceContext* g_pImmediateContext_02ea1444;

// src: GUESS (confidence: low)
class DynamicBuffer_00835de0
{
public:
    // src: GUESS (confidence: medium) [0x00835de0]
    void Upload();

    ID3D11Resource* m_buffer; // +0x00
    void* m_data;             // +0x04
    bool m_dirty;             // +0x08
    int m_0C;
    unsigned int m_size;      // +0x10
    int m_14;
    int m_18;
};

void DynamicBuffer_00835de0::Upload()
{
    if (m_18 == 0 || !m_dirty)
        return;
    MappedSubresource_00835de0 mapped;
    g_pImmediateContext_02ea1444->Map(m_buffer, 0, 4, 0, &mapped);
    memcpy(mapped.pData, m_data, m_size);
    g_pImmediateContext_02ea1444->Unmap(m_buffer, 0);
    m_dirty = false;
}
