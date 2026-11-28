// c5d-cflags: -/EHsc +/Ob0
#include "OstreamSentry_10002820.h"

OstreamSentry_10002820::OstreamSentry_10002820(std::ostream& os)
    : m_os(os)
{
    if (m_os.rdbuf() != 0) {
        m_os.rdbuf()->_Lock();
    }
    if (os.good() && os.tie() != 0) {
        os.tie()->flush();
    }
    m_bOk = os.good();
}
