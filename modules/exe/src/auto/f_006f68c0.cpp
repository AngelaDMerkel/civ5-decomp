#include "FrameAllocator_004c4620.h"

FrameRecord80_004c4620* FrameAllocator_004c4620::PushRecord80(const FrameRecord80_004c4620& kRecord)
{
    return PushCopy(kRecord, 0x100, 0x74);
}
