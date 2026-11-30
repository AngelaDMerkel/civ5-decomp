// Primary slot 1: starts the sink with this object's id; on success caches its handle.
#include "Unk_00b87e84.h"

bool Unk_00b87e84::Open() {
    int iId = m_iId;
    bool bOk = Begin(iId, 1, 0, 0) == 0;
    if (bOk) {
        m_iHandle = GetHandle();
    }
    return bOk;
}
