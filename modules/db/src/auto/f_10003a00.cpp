#include "Database/Connection.h"
#include "sqlite3_api.h"

namespace Database {

bool Connection::Execute(const char* szSQL, int iLength) const {
    sqlite3_stmt* pStmt = 0;
    if (sqlite3_prepare_v2(m_pDb, szSQL, iLength, &pStmt, 0) != 0) {
        const char* szErr = m_pDb ? sqlite3_errmsg(m_pDb) : 0;
        IDatabaseLogger* pLogger = m_pLogger;
        if (pLogger != 0) {
            pLogger->LogMessage(szErr, 2);
        }
        return false;
    }
    if (pStmt == 0) {
        return false;
    }
    int rc;
    do {
        rc = sqlite3_step(pStmt);
    } while (rc == 0 || rc == 100);
    CheckResult(sqlite3_finalize(pStmt));
    if (rc != 101) {
        const char* szErr = m_pDb ? sqlite3_errmsg(m_pDb) : 0;
        IDatabaseLogger* pLogger = m_pLogger;
        if (pLogger != 0) {
            pLogger->LogMessage(szErr, 2);
        }
    }
    return rc == 101;
}

}  // namespace Database
