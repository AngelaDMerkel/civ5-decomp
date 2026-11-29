// c5d-cflags: -/EHsc -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"
#include "sqlite3_api.h"

namespace Database {

void Connection::Close() {
    m_map1.clear();
    m_map2.clear();
    if (m_pDb != 0) {
        sqlite3_stmt* pStmt = sqlite3_next_stmt(m_pDb, 0);
        while (pStmt != 0) {
            if (sqlite3_finalize(pStmt) != 0) {
                const char* szErr = m_pDb ? sqlite3_errmsg(m_pDb) : 0;
                IDatabaseLogger* pLogger = m_pLogger;
                if (pLogger != 0) {
                    pLogger->LogMessage(szErr, 2);
                }
            }
            pStmt = sqlite3_next_stmt(m_pDb, 0);
        }
        if (sqlite3_close(m_pDb) != 0) {
            const char* szErr = m_pDb ? sqlite3_errmsg(m_pDb) : 0;
            IDatabaseLogger* pLogger = m_pLogger;
            if (pLogger != 0) {
                pLogger->LogMessage(szErr, 2);
            }
        } else {
            m_pDb = 0;
        }
    }
}

}  // namespace Database
