#include "FrameAllocator_004c4620.h"

FrameRecordA0_004c4620* FrameAllocator_004c4620::PushRecordA0(const FrameRecordA0_004c4620& kRecord)
{
    return PushCopy(kRecord, 0x100, 0x72);
}
