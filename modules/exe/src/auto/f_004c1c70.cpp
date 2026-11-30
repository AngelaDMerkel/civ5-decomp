#include "FrameAllocator_004c4620.h"

FrameCommandD_004c4620* FrameAllocator_004c4620::AllocCommandD()
{
    return Alloc<FrameCommandD_004c4620>(0x80, 0x18);
}
