// c5d-cflags: +/GS- -/arch:SSE2 +/arch:SSE -/GL
#include <windows.h>

// src: GUESS (confidence: low) [0x00985440]
extern const GUID g_guidUtility_00985440;
// src: GUESS (confidence: low) [0x00984e4c]
extern const GUID g_guidA_00984e4c;
// src: GUESS (confidence: low) [0x00984e5c]
extern const GUID g_guidB_00984e5c;
// src: GUESS (confidence: low) [0x00984e6c]
extern const GUID g_guidC_00984e6c;

// src: GUESS (confidence: low) [0x006c8790]
GUID __stdcall GetGuid_006c8790();

// src: SDK
class CvEngineUtilityImpl
{
public:
    // src: SDK [0x006c9060]
    virtual CvEngineUtilityImpl* __stdcall QueryInterface(GUID guidInterface);

    // src: GUESS (confidence: low)
    int m_refCount;
};

CvEngineUtilityImpl* __stdcall CvEngineUtilityImpl::QueryInterface(GUID guidInterface)
{
    if (guidInterface == GUID(g_guidUtility_00985440) ||
        guidInterface == GUID(g_guidA_00984e4c) ||
        guidInterface == GUID(g_guidB_00984e5c) ||
        guidInterface == GUID(g_guidC_00984e6c) ||
        guidInterface == GetGuid_006c8790())
    {
        ++m_refCount;
        return this;
    }
    return 0;
}
