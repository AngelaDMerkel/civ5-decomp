#include <string.h>
#include "Unk_03010580.h"

// src: SDK (DXGI_SWAP_CHAIN_DESC)
struct SwapChainDesc_00823b90
{
    unsigned int m_width;
    unsigned int m_height;
    unsigned int m_refreshNum;
    unsigned int m_refreshDen;
    unsigned int m_format;
    unsigned int m_scanlineOrdering;
    unsigned int m_scaling;
    unsigned int m_sampleCount;
    unsigned int m_sampleQuality;
    unsigned int m_bufferUsage;
    unsigned int m_bufferCount;
    void* m_outputWindow;
    int m_windowed;
    unsigned int m_swapEffect;
    unsigned int m_flags;
};

// src: GUESS (confidence: medium) [0x00823b90]
void __stdcall GetBackBufferFormat_00823b90(unsigned int* format, unsigned int* sampleCount)
{
    SwapChainDesc_00823b90 desc;
    memset(&desc, 0, sizeof(desc));
    if (g_comObject_03010580)
        g_comObject_03010580->GetDesc(&desc);
    *format = desc.m_format;
    *sampleCount = desc.m_sampleCount;
}
