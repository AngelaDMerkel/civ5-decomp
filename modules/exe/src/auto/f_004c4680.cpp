#include "FrameAllocator_004c4620.h"

FrameCommandB_004c4620* FrameAllocator_004c4620::AllocCommandB()
{
    return Alloc<FrameCommandB_004c4620>(0x80, 0x80);
}
