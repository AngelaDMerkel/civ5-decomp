#include "FrameAllocator_004c4620.h"

FrameCommandH_004c4620* FrameAllocator_004c4620::AllocCommandH()
{
    FrameBuffer_004c4620& b = m_aBuffers[m_iFrame & 1];
    LONG off = InterlockedExchangeAdd(&b.m_lUsed, 0x100);
    char* p = b.m_aData + off;
    new (p) FrameBlockHeader_004c4620(0x100, 0x33);
    return new (p + sizeof(FrameBlockHeader_004c4620)) FrameCommandH_004c4620();
}
