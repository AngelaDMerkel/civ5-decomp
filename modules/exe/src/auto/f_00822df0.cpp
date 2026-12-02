// c5d-cflags: -/GL
#include <string.h>

// src: SDK (D3D11)
struct ID3D11BlendState;

// src: SDK (D3D11)
struct D3D11_RENDER_TARGET_BLEND_DESC {
    int BlendEnable;
    int SrcBlend;
    int DestBlend;
    int BlendOp;
    int SrcBlendAlpha;
    int DestBlendAlpha;
    int BlendOpAlpha;
    unsigned char RenderTargetWriteMask;
};

// src: SDK (D3D11)
struct D3D11_BLEND_DESC {
    int AlphaToCoverageEnable;
    int IndependentBlendEnable;
    D3D11_RENDER_TARGET_BLEND_DESC RenderTarget[8];
};

// Only the slots this file calls are named; the rest keep the vtable layout.
// src: SDK (D3D11)
struct ID3D11Device {
    virtual void __stdcall Slot00() = 0; virtual void __stdcall Slot01() = 0;
    virtual void __stdcall Slot02() = 0; virtual void __stdcall Slot03() = 0;
    virtual void __stdcall Slot04() = 0; virtual void __stdcall Slot05() = 0;
    virtual void __stdcall Slot06() = 0; virtual void __stdcall Slot07() = 0;
    virtual void __stdcall Slot08() = 0; virtual void __stdcall Slot09() = 0;
    virtual void __stdcall Slot10() = 0; virtual void __stdcall Slot11() = 0;
    virtual void __stdcall Slot12() = 0; virtual void __stdcall Slot13() = 0;
    virtual void __stdcall Slot14() = 0; virtual void __stdcall Slot15() = 0;
    virtual void __stdcall Slot16() = 0; virtual void __stdcall Slot17() = 0;
    virtual void __stdcall Slot18() = 0; virtual void __stdcall Slot19() = 0;
    virtual long __stdcall CreateBlendState(const D3D11_BLEND_DESC* desc, ID3D11BlendState** state) = 0;
};

// src: GUESS (confidence: medium) [0x02ea143c]
extern ID3D11Device* g_pDevice_02ea143c;

// Builds a blend state whose first render target uses the given blend settings.
// src: GUESS (confidence: medium)
ID3D11BlendState* __stdcall CreateSimpleBlendState_00822df0(bool enable, int srcBlend, int destBlend, int blendOp,
                                                            int srcBlendAlpha, int destBlendAlpha, int blendOpAlpha,
                                                            unsigned char writeMask)
{
    ID3D11BlendState* state;
    D3D11_BLEND_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.AlphaToCoverageEnable = 0;
    desc.IndependentBlendEnable = 0;
    desc.RenderTarget[0].BlendEnable = enable ? 1 : 0;
    desc.RenderTarget[0].SrcBlend = srcBlend;
    desc.RenderTarget[0].DestBlend = destBlend;
    desc.RenderTarget[0].BlendOp = blendOp;
    desc.RenderTarget[0].SrcBlendAlpha = srcBlendAlpha;
    desc.RenderTarget[0].DestBlendAlpha = destBlendAlpha;
    desc.RenderTarget[0].BlendOpAlpha = blendOpAlpha;
    desc.RenderTarget[0].RenderTargetWriteMask = writeMask;
    g_pDevice_02ea143c->CreateBlendState(&desc, &state);
    return state;
}
