#include "FrameAllocator_004c4620.h"

FrameCommandA_004c4620* FrameAllocator_004c4620::AllocCommandA()
{
    return Alloc<FrameCommandA_004c4620>(0x100, 0x72);
}
