#include "CvDLLUtility.h"

#include <cstdint>
#include <cstring>

// src: SDK
// src: EXE 0x100581680
struct GUID
{
    std::uint32_t timeLow;
    std::uint16_t timeMid;
    std::uint16_t timeHigh;
    std::uint8_t tail[8];
};

namespace {

bool operator==(const GUID& lhs, const GUID& rhs)
{
    return std::memcmp(&lhs, &rhs, sizeof(lhs)) == 0;
}

// src: SDK
GUID unknownInterfaceId()
{
    return {0xd89ba82f, 0x9fa3, 0x4696, {0xb3, 0xf4, 0x52, 0xbd, 0xb1, 0x01, 0xcf, 0xb2}};
}

GUID engineUtility1Id()
{
    return {0xb044bced, 0xe001, 0x42ef, {0x9a, 0x42, 0x03, 0xa8, 0xb0, 0x9c, 0x13, 0x62}};
}

GUID engineUtility2Id()
{
    return {0xb4f5594d, 0xbba4, 0x4a4c, {0x9b, 0xbd, 0xce, 0xdf, 0x4c, 0xd1, 0x0f, 0x2d}};
}

GUID engineUtility3Id()
{
    return {0xf95cb893, 0x6d19, 0x4584, {0xa7, 0x41, 0x6f, 0x64, 0xb8, 0x55, 0xc7, 0xe9}};
}

GUID engineUtility4Id()
{
    return {0xdd8a29a2, 0xe752, 0x4bf7, {0x9e, 0xe0, 0x42, 0xb8, 0x15, 0x5f, 0x17, 0x5f}};
}

}  // namespace

// src: EXE 0x100581680
void* CvDLLUtility::QueryInterface(GUID interfaceId)
{
    if (interfaceId == unknownInterfaceId() || interfaceId == engineUtility1Id() ||
        interfaceId == engineUtility2Id() || interfaceId == engineUtility3Id() ||
        interfaceId == engineUtility4Id())
    {
        ++m_referenceCount;
        return this;
    }

    return nullptr;
}
