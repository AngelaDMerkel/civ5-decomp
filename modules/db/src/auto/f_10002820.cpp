// c5d-cflags: -/EHsc +/Ob0
#include "OstreamSentry_10002820.h"

OstreamSentry_10002820::~OstreamSentry_10002820()
{
    m_os._Osfx();
    if (m_os.rdbuf() != 0) {
        m_os.rdbuf()->_Unlock();
    }
}
