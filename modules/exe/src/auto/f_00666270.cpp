#include "FrameAllocator_004c4620.h"

FrameRecord314_004c4620* FrameAllocator_004c4620::AllocRecord314()
{
    FrameBuffer_004c4620& b = m_aBuffers[m_iFrame & 1];
    LONG off = InterlockedExchangeAdd(&b.m_lUsed, 0x380);
    char* p = b.m_aData + off;
    new (p) FrameBlockHeader_004c4620(0x380, 0x65);
    return new (p + sizeof(FrameBlockHeader_004c4620)) FrameRecord314_004c4620();
}
