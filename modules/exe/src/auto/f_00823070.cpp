// c5d-cflags: -/GL
// src: SDK (D3D11)
struct ID3D11Buffer;

// src: SDK (D3D11)
struct D3D11_BUFFER_DESC
{
    unsigned int ByteWidth;
    int Usage;
    unsigned int BindFlags;
    unsigned int CPUAccessFlags;
    unsigned int MiscFlags;
    unsigned int StructureByteStride;
};

// src: SDK (D3D11)
struct D3D11_SUBRESOURCE_DATA;

// Only the slot this file calls is named; the rest keep the vtable layout.
// src: SDK (D3D11)
struct ID3D11Device
{
    virtual void __stdcall Slot00() = 0;
    virtual void __stdcall Slot01() = 0;
    virtual void __stdcall Slot02() = 0;
    virtual long __stdcall CreateBuffer(const D3D11_BUFFER_DESC* desc, const D3D11_SUBRESOURCE_DATA* data,
                                        ID3D11Buffer** buffer) = 0;
};

// src: GUESS (confidence: medium) [0x02ea143c]
extern ID3D11Device* g_pDevice_02ea143c;

// src: GUESS (confidence: low)
struct CachedBuffer_00823070
{
    ID3D11Buffer* m_buffer;
    unsigned int m_size;
};

// src: GUESS (confidence: low)
class ConstantBufferCache_00823070
{
public:
    void GetBuffer(unsigned int size, ID3D11Buffer** out);

private:
    char m_pad00[0x31f64];
    CachedBuffer_00823070 m_buffers[0x400];    // +0x31f64
    char m_pad33f64[0xc];
    unsigned int m_count;                       // +0x33f70
};

// src: GUESS (confidence: low) [0x00823070]
void ConstantBufferCache_00823070::GetBuffer(unsigned int size, ID3D11Buffer** out)
{
    size = (size + 0xff) & ~0xffu;
    for (unsigned int i = 0; i < m_count; ++i)
    {
        if (m_buffers[i].m_size == size)
        {
            *out = m_buffers[i].m_buffer;
            return;
        }
    }

    ID3D11Buffer* buffer = 0;
    D3D11_BUFFER_DESC desc;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;
    desc.ByteWidth = size;
    desc.BindFlags = 4;
    desc.CPUAccessFlags = 0x10000;
    desc.Usage = 2;
    g_pDevice_02ea143c->CreateBuffer(&desc, 0, &buffer);
    m_buffers[m_count].m_buffer = buffer;
    m_buffers[m_count].m_size = size;
    ++m_count;
    *out = buffer;
}
