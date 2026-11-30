#include "FrameAllocator_004c4620.h"

FrameTextCommand_004c4620* FrameAllocator_004c4620::AllocText()
{
    return Alloc<FrameTextCommand_004c4620>(0x180, 0x30);
}
