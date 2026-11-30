#include "FrameAllocator_004c4620.h"

FrameRecord190_004c4620* FrameAllocator_004c4620::PushRecord190(const FrameRecord190_004c4620& kRecord)
{
    return PushCopy(kRecord, 0x200, 0x3f);
}
