// c5d-cflags: +/GS- -/arch:SSE2 +/arch:SSE
#include <windows.h>


// src: GUESS (confidence: low)
// src: GUESS (confidence: low) [0x00984934]
extern const GUID g_guidA_00984934;
// src: GUESS (confidence: low) [0x00984944]
extern const GUID g_guidB_00984944;

// src: GUESS (confidence: low)
class RefObject_006c7a90
{
public:
    // src: GUESS (confidence: low) [0x006c7a90]
    virtual RefObject_006c7a90* __stdcall QueryInterface(GUID iid);

    // src: GUESS (confidence: low)
    int m_refCount;
};

RefObject_006c7a90* __stdcall RefObject_006c7a90::QueryInterface(GUID iid)
{
    if (iid == GUID(g_guidA_00984934) || iid == GUID(g_guidB_00984944)) {
        ++m_refCount;
        return this;
    }
    return 0;
}
