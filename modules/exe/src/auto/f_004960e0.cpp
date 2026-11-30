#include "FrameAllocator_004c4620.h"

FrameCommandE_004c4620* FrameAllocator_004c4620::AllocCommandE()
{
    return Alloc<FrameCommandE_004c4620>(0x80, 2);
}
