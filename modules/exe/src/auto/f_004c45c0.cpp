#include "FrameAllocator_004c4620.h"

FrameCommandF_004c4620* FrameAllocator_004c4620::AllocCommandF()
{
    return Alloc<FrameCommandF_004c4620>(0x80, 0xa5);
}
