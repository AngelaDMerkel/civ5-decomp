#include "FrameAllocator_004c4620.h"

FrameCommandG_004c4620* FrameAllocator_004c4620::AllocCommandG()
{
    FrameBuffer_004c4620& b = m_aBuffers[m_iFrame & 1];
    LONG off = InterlockedExchangeAdd(&b.m_lUsed, 0x80);
    char* p = b.m_aData + off;
    new (p) FrameBlockHeader_004c4620(0x80, 0x60);
    return new (p + sizeof(FrameBlockHeader_004c4620)) FrameCommandG_004c4620();
}
