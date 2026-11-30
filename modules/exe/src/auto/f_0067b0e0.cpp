#include "FrameAllocator_004c4620.h"

FrameRectCommand_004c4620* FrameAllocator_004c4620::AllocRect()
{
    return Alloc<FrameRectCommand_004c4620>(0x80, 0x52);
}
