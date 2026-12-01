// c5d-cflags: -/EHsc -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"
#include "sqlite3_api.h"

// src: GUESS (confidence: low)
extern "C" int g_alloc_100789b8;
// src: GUESS (confidence: low)
void Free_1000ecc0(void* p);
// src: GUESS (confidence: low)
const char* DupStr_10025040(void* alloc, const char* s);
// src: GUESS [0x10002c20] (confidence: high)
bool PrepareCommand_10002c20(Database::Command* pCmd, const char* szSQL, int iLength);

namespace Database {

Results::Results(const Results& kOther)
    : m_szColumns(0), m_bSingleQuery(kOther.m_bSingleQuery), m_columnPositions(kOther.m_columnPositions) {
    if (kOther.m_szColumns != 0) {
        const char* szColumns = kOther.GetColumns();
        if (m_szColumns != 0) {
            Free_1000ecc0((void*)m_szColumns);
        }
        m_szColumns = 0;
        if (szColumns != 0) {
            m_szColumns = DupStr_10025040(&g_alloc_100789b8, szColumns);
        }
    }
    m_Command.connection = kOther.m_Command.connection;
    if (kOther.m_Command.stmt != 0) {
        PrepareCommand_10002c20(&m_Command, sqlite3_sql(kOther.m_Command.stmt), -1);
    } else {
        m_Command.stmt = 0;
    }
}

}  // namespace Database
