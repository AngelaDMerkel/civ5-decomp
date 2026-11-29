// c5d-cflags: -/EHsc -/GL +/GS-
// c5d-pch: string
#define CVGAMEDATABASE_API __declspec(dllexport)
#include <string.h>
#include "Database/Connection.h"
#include "sqlite3_api.h"

namespace Database {

int Connection::Count(const char* szTable, bool bCacheStatement) {
    std::string strTable(szTable);
    stdext::hash_map<std::string, unsigned int, StringHashCompare_10002420>::iterator itCount = m_map2.find(strTable);
    if (itCount != m_map2.end() && sqlite3_total_changes(m_pDb) == 0) {
        return itCount->second;
    }

    bool bNewStatement = false;
    {
        sqlite3_stmt* pStmt;
        stdext::hash_map<std::string, int, StringHashCompare_10002420>::iterator itStmt = m_map1.find(strTable);
        if (itStmt == m_map1.end()) {
            bNewStatement = true;
            char szSQL[256];
            memset(szSQL, 0, sizeof(szSQL));
            strcpy(szSQL, "select count(*) from ");
            strcat(szSQL, szTable);
            if (sqlite3_prepare_v2(m_pDb, szSQL, 256, &pStmt, 0) != 0) {
                const char* szErr = m_pDb ? sqlite3_errmsg(m_pDb) : 0;
                IDatabaseLogger* pLogger = m_pLogger;
                if (pLogger != 0) {
                    pLogger->LogMessage(szErr, 2);
                }
                return -1;
            }
            if (bCacheStatement) {
                m_map1[strTable] = (int)pStmt;
            }
        } else {
            pStmt = (sqlite3_stmt*)itStmt->second;
            if (sqlite3_clear_bindings(pStmt) != 0) {
                const char* szErr = m_pDb ? sqlite3_errmsg(m_pDb) : 0;
                IDatabaseLogger* pLogger = m_pLogger;
                if (pLogger != 0) {
                    pLogger->LogMessage(szErr, 2);
                }
            }
        }

        if (sqlite3_step(pStmt) == 100) {
            int iCount = sqlite3_column_int(pStmt, 0);
            m_map2[strTable] = iCount;
            if (bCacheStatement || !bNewStatement) {
                CheckResult(sqlite3_clear_bindings(pStmt));
                CheckResult(sqlite3_reset(pStmt));
            } else {
                CheckResult(sqlite3_finalize(pStmt));
            }
            return iCount;
        }
        return -1;
    }
}

}  // namespace Database
