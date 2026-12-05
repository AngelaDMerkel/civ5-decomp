// c5d-cflags: -/GL
// src: SDK (D3D11)
struct ID3D11Resource;

// src: SDK (D3D11)
struct ID3D11Texture2D
{
    virtual long __stdcall QueryInterface(const void* riid, void** obj) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// src: SDK (D3D11)
struct ID3D11DepthStencilView;

// src: SDK (D3D11)
struct DXGI_SAMPLE_DESC
{
    unsigned int Count;
    unsigned int Quality;
};

// src: SDK (D3D11)
struct D3D11_TEXTURE2D_DESC
{
    unsigned int Width;
    unsigned int Height;
    unsigned int MipLevels;
    unsigned int ArraySize;
    int Format;
    DXGI_SAMPLE_DESC SampleDesc;
    int Usage;
    unsigned int BindFlags;
    unsigned int CPUAccessFlags;
    unsigned int MiscFlags;
};

// src: SDK (D3D11)
struct D3D11_TEX2D_DSV
{
    unsigned int MipSlice;
};

// src: SDK (D3D11)
struct D3D11_DEPTH_STENCIL_VIEW_DESC
{
    int Format;
    int ViewDimension;
    unsigned int Flags;
    union
    {
        D3D11_TEX2D_DSV Texture2D;
        unsigned int m_raw[3];
    };
};

// src: SDK (D3D11)
struct D3D11_SUBRESOURCE_DATA;

// Only the slots this file calls are named; the rest keep the vtable layout.
// src: SDK (D3D11)
struct ID3D11Device
{
    virtual void __stdcall Slot00() = 0;
    virtual void __stdcall Slot01() = 0;
    virtual void __stdcall Slot02() = 0;
    virtual void __stdcall Slot03() = 0;
    virtual void __stdcall Slot04() = 0;
    virtual long __stdcall CreateTexture2D(const D3D11_TEXTURE2D_DESC* desc, const D3D11_SUBRESOURCE_DATA* data,
                                           ID3D11Texture2D** texture) = 0;
    virtual void __stdcall Slot06() = 0;
    virtual void __stdcall Slot07() = 0;
    virtual void __stdcall Slot08() = 0;
    virtual void __stdcall Slot09() = 0;
    virtual long __stdcall CreateDepthStencilView(ID3D11Texture2D* resource,
                                                  const D3D11_DEPTH_STENCIL_VIEW_DESC* desc,
                                                  ID3D11DepthStencilView** view) = 0;
};

// src: GUESS (confidence: medium) [0x02ea143c]
extern ID3D11Device* g_pDevice_02ea143c;
// src: GUESS (confidence: low) [0x02cdad9c]
extern int g_state_02e49edc;

// src: GUESS (confidence: low) [0x00825350]
ID3D11DepthStencilView* __stdcall CreateDepthStencil_00825350(unsigned int width, unsigned int height, int format,
                                                    unsigned int samples, unsigned int flags)
{
    bool cube = (flags & 1) && g_state_02e49edc < 9;

    D3D11_TEXTURE2D_DESC td;
    td.Width = width;
    td.Height = height;
    td.MipLevels = 1;
    td.ArraySize = cube ? 6 : 1;
    td.Format = format;
    td.Usage = 0;
    td.BindFlags = 0x40;
    td.CPUAccessFlags = 0;
    td.SampleDesc.Count = samples;
    td.SampleDesc.Quality = 0;
    td.MiscFlags = cube ? 4 : 0;

    ID3D11Texture2D* texture;
    g_pDevice_02ea143c->CreateTexture2D(&td, 0, &texture);

    D3D11_DEPTH_STENCIL_VIEW_DESC dd;
    dd.Format = format;
    dd.ViewDimension = samples > 1 ? 5 : 3;
    dd.Flags = 0;
    dd.Texture2D.MipSlice = 0;

    ID3D11DepthStencilView* view;
    g_pDevice_02ea143c->CreateDepthStencilView(texture, &dd, &view);
    if (texture)
        texture->Release();
    return view;
}
