// src: GUESS (confidence: low)
struct ResourceSlot_008233a0 {
    // src: GUESS (confidence: low)
    void* m_pResource;   // +0x000
    unsigned char m_pad4[0x398 - 4];
};

// src: GUESS (confidence: low)
extern ResourceSlot_008233a0 g_akResourceSlots_008233a0[];

// src: SDK (D3D11)
struct ID3D11Resource {
    virtual long __stdcall QueryInterface(const void* riid, void** object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

// src: SDK (D3D11)
struct ID3D11View {
    virtual void __stdcall Slot00() = 0; virtual void __stdcall Slot01() = 0;
    virtual void __stdcall Slot02() = 0; virtual void __stdcall Slot03() = 0;
    virtual void __stdcall Slot04() = 0; virtual void __stdcall Slot05() = 0;
    virtual void __stdcall Slot06() = 0;
    virtual void __stdcall GetResource(ID3D11Resource** resource) = 0;
};

// The back buffer's render-target view.
// src: GUESS (confidence: low) [0x02e96d74]
extern ID3D11View* g_pBackBufferView_02e96d74;

// src: GUESS (confidence: low)
struct ResolveDesc_00823540 {
    unsigned char m_pad0[0x10];
    // src: GUESS (confidence: low)
    int m_iSource;   // +0x10
    // src: GUESS (confidence: low)
    int m_iDest;     // +0x14
    // src: GUESS (confidence: low)
    int m_eFormat;   // +0x18
};

// Only the slots this file calls are named; the rest keep the vtable layout.
// src: SDK (D3D11)
struct ID3D11DeviceContext {
    virtual void __stdcall Slot00() = 0;
    virtual void __stdcall Slot01() = 0;
    virtual void __stdcall Slot02() = 0;
    virtual void __stdcall Slot03() = 0;
    virtual void __stdcall Slot04() = 0;
    virtual void __stdcall Slot05() = 0;
    virtual void __stdcall Slot06() = 0;
    virtual void __stdcall Slot07() = 0;
    virtual void __stdcall Slot08() = 0;
    virtual void __stdcall Slot09() = 0;
    virtual void __stdcall Slot10() = 0;
    virtual void __stdcall Slot11() = 0;
    virtual void __stdcall Slot12() = 0;
    virtual void __stdcall Slot13() = 0;
    virtual void __stdcall Slot14() = 0;
    virtual void __stdcall Slot15() = 0;
    virtual void __stdcall Slot16() = 0;
    virtual void __stdcall Slot17() = 0;
    virtual void __stdcall Slot18() = 0;
    virtual void __stdcall Slot19() = 0;
    virtual void __stdcall Slot20() = 0;
    virtual void __stdcall Slot21() = 0;
    virtual void __stdcall Slot22() = 0;
    virtual void __stdcall Slot23() = 0;
    virtual void __stdcall Slot24() = 0;
    virtual void __stdcall Slot25() = 0;
    virtual void __stdcall Slot26() = 0;
    virtual void __stdcall Slot27() = 0;
    virtual void __stdcall Slot28() = 0;
    virtual void __stdcall Slot29() = 0;
    virtual void __stdcall Slot30() = 0;
    virtual void __stdcall Slot31() = 0;
    virtual void __stdcall Slot32() = 0;
    virtual void __stdcall Slot33() = 0;
    virtual void __stdcall Slot34() = 0;
    virtual void __stdcall Slot35() = 0;
    virtual void __stdcall Slot36() = 0;
    virtual void __stdcall Slot37() = 0;
    virtual void __stdcall Slot38() = 0;
    virtual void __stdcall Slot39() = 0;
    virtual void __stdcall Slot40() = 0;
    virtual void __stdcall Slot41() = 0;
    virtual void __stdcall Slot42() = 0;
    virtual void __stdcall Slot43() = 0;
    virtual void __stdcall Slot44() = 0;
    virtual void __stdcall Slot45() = 0;
    virtual void __stdcall Slot46() = 0;
    virtual void __stdcall Slot47() = 0;
    virtual void __stdcall Slot48() = 0;
    virtual void __stdcall Slot49() = 0;
    virtual void __stdcall Slot50() = 0;
    virtual void __stdcall Slot51() = 0;
    virtual void __stdcall Slot52() = 0;
    virtual void __stdcall Slot53() = 0;
    virtual void __stdcall Slot54() = 0;
    virtual void __stdcall Slot55() = 0;
    virtual void __stdcall Slot56() = 0;
    virtual void __stdcall ResolveSubresource(ID3D11Resource* dst, unsigned int dstSubresource, ID3D11Resource* src,
                                              unsigned int srcSubresource, int format) = 0;
};

// Resolves a multisampled slot into another; slot 0 stands for the back buffer.
// src: GUESS (confidence: low) [0x00823540]
void __stdcall ResolvePair_00823540(ID3D11DeviceContext* pContext, const ResolveDesc_00823540* pDesc)
{
    ID3D11Resource* pSource = (ID3D11Resource*)g_akResourceSlots_008233a0[pDesc->m_iSource].m_pResource;
    ID3D11Resource* pDest = (ID3D11Resource*)g_akResourceSlots_008233a0[pDesc->m_iDest].m_pResource;
    if (pDesc->m_iSource == 0)
        g_pBackBufferView_02e96d74->GetResource(&pSource);
    if (pDesc->m_iDest == 0)
        g_pBackBufferView_02e96d74->GetResource(&pDest);
    int format = pDesc->m_eFormat;
    if (format == 0x102)
        format = 0x1c;
    pContext->ResolveSubresource(pDest, 0, pSource, 0, format);
    if (pDesc->m_iSource == 0)
        pSource->Release();
    if (pDesc->m_iDest == 0)
        pDest->Release();
}
