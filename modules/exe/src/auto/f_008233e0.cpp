// src: SDK (D3D11)
struct ID3D11Device;
// src: SDK (D3D11)
struct ID3D11Resource;

// src: SDK (D3D11)
struct D3D11_BOX {
    unsigned int left;
    unsigned int top;
    unsigned int front;
    unsigned int right;
    unsigned int bottom;
    unsigned int back;
};

// Only the slots this file calls are named; the rest keep the vtable layout.
// src: SDK (D3D11)
struct ID3D11DeviceContext {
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
    virtual void __stdcall Slot20() = 0; virtual void __stdcall Slot21() = 0;
    virtual void __stdcall Slot22() = 0; virtual void __stdcall Slot23() = 0;
    virtual void __stdcall Slot24() = 0; virtual void __stdcall Slot25() = 0;
    virtual void __stdcall Slot26() = 0; virtual void __stdcall Slot27() = 0;
    virtual void __stdcall Slot28() = 0; virtual void __stdcall Slot29() = 0;
    virtual void __stdcall Slot30() = 0; virtual void __stdcall Slot31() = 0;
    virtual void __stdcall Slot32() = 0; virtual void __stdcall Slot33() = 0;
    virtual void __stdcall Slot34() = 0; virtual void __stdcall Slot35() = 0;
    virtual void __stdcall Slot36() = 0; virtual void __stdcall Slot37() = 0;
    virtual void __stdcall Slot38() = 0; virtual void __stdcall Slot39() = 0;
    virtual void __stdcall Slot40() = 0; virtual void __stdcall Slot41() = 0;
    virtual void __stdcall Slot42() = 0; virtual void __stdcall Slot43() = 0;
    virtual void __stdcall Slot44() = 0; virtual void __stdcall Slot45() = 0;
    virtual void __stdcall Slot46() = 0; virtual void __stdcall Slot47() = 0;
    virtual void __stdcall UpdateSubresource(ID3D11Resource* dst, unsigned int dstSubresource, const D3D11_BOX* dstBox,
                                             const void* srcData, unsigned int srcRowPitch,
                                             unsigned int srcDepthPitch) = 0;
    virtual void __stdcall Slot49() = 0; virtual void __stdcall Slot50() = 0;
    virtual void __stdcall Slot51() = 0; virtual void __stdcall Slot52() = 0;
    virtual void __stdcall Slot53() = 0; virtual void __stdcall Slot54() = 0;
    virtual void __stdcall Slot55() = 0; virtual void __stdcall Slot56() = 0;
    virtual void __stdcall Slot57() = 0; virtual void __stdcall Slot58() = 0;
    virtual void __stdcall Slot59() = 0; virtual void __stdcall Slot60() = 0;
    virtual void __stdcall Slot61() = 0; virtual void __stdcall Slot62() = 0;
    virtual void __stdcall Slot63() = 0; virtual void __stdcall Slot64() = 0;
    virtual void __stdcall Slot65() = 0; virtual void __stdcall Slot66() = 0;
    virtual void __stdcall Slot67() = 0; virtual void __stdcall Slot68() = 0;
    virtual void __stdcall Slot69() = 0; virtual void __stdcall Slot70() = 0;
    virtual void __stdcall Slot71() = 0; virtual void __stdcall Slot72() = 0;
    virtual void __stdcall Slot73() = 0; virtual void __stdcall Slot74() = 0;
    virtual void __stdcall Slot75() = 0; virtual void __stdcall Slot76() = 0;
    virtual void __stdcall Slot77() = 0; virtual void __stdcall Slot78() = 0;
    virtual void __stdcall Slot79() = 0; virtual void __stdcall Slot80() = 0;
    virtual void __stdcall Slot81() = 0; virtual void __stdcall Slot82() = 0;
    virtual void __stdcall Slot83() = 0; virtual void __stdcall Slot84() = 0;
    virtual void __stdcall Slot85() = 0; virtual void __stdcall Slot86() = 0;
    virtual void __stdcall Slot87() = 0; virtual void __stdcall Slot88() = 0;
    virtual void __stdcall Slot89() = 0; virtual void __stdcall Slot90() = 0;
    virtual void __stdcall Slot91() = 0; virtual void __stdcall Slot92() = 0;
    virtual void __stdcall Slot93() = 0; virtual void __stdcall Slot94() = 0;
    virtual void __stdcall Slot95() = 0; virtual void __stdcall Slot96() = 0;
    virtual void __stdcall Slot97() = 0; virtual void __stdcall Slot98() = 0;
    virtual void __stdcall Slot99() = 0; virtual void __stdcall Slot100() = 0;
    virtual void __stdcall Slot101() = 0; virtual void __stdcall Slot102() = 0;
    virtual void __stdcall Slot103() = 0; virtual void __stdcall Slot104() = 0;
    virtual void __stdcall Slot105() = 0; virtual void __stdcall Slot106() = 0;
    virtual void __stdcall Slot107() = 0; virtual void __stdcall Slot108() = 0;
    virtual void __stdcall Slot109() = 0; virtual void __stdcall Slot110() = 0;
    virtual void __stdcall Slot111() = 0;
    virtual int __stdcall GetType() = 0;
};

// Set when the driver has no native command lists, so a boxed UpdateSubresource
// on a deferred context needs its source pointer moved back by the box origin.
// src: GUESS (confidence: medium) [0x00b30f34]
extern bool g_bUpdateSubresourceWorkaround_00b30f34;

// src: GUESS (confidence: medium)
long __cdecl UpdateSubresourceWorkaround_008233e0(ID3D11Device* device, ID3D11DeviceContext* context,
                                                  ID3D11Resource* dst, unsigned int dstSubresource,
                                                  const D3D11_BOX* dstBox, const void* srcData,
                                                  unsigned int srcBytesPerElement, unsigned int srcRowPitch,
                                                  unsigned int srcDepthPitch, bool* didWorkaround)
{
    bool needWorkaround = false;
    if (dstBox && context->GetType() == 1 && g_bUpdateSubresourceWorkaround_00b30f34)
        needWorkaround = true;

    const void* adjustedSrcData = srcData;
    if (needWorkaround)
    {
        D3D11_BOX alignedBox = *dstBox;
        adjustedSrcData = (const char*)srcData - alignedBox.left * srcBytesPerElement
                          - alignedBox.top * srcRowPitch - alignedBox.front * srcDepthPitch;
    }
    context->UpdateSubresource(dst, dstSubresource, dstBox, adjustedSrcData, srcRowPitch, srcDepthPitch);
    if (didWorkaround)
        *didWorkaround = needWorkaround;
    return 0;
}
