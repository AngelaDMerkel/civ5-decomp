// c5d-cflags: -/EHsc -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"
#include "sqlite3_api.h"

namespace Database {

void Connection::ClearCountCache() {
    for (stdext::hash_map<std::string, int>::iterator it = m_map1.begin(); it != m_map1.end(); ++it) {
        if (sqlite3_finalize(reinterpret_cast<sqlite3_stmt*>(it->second)) != 0) {
            const char* szErr = m_pDb ? sqlite3_errmsg(m_pDb) : 0;
            IDatabaseLogger* pLogger = m_pLogger;
            if (pLogger != 0) {
                pLogger->LogMessage(szErr, 2);
            }
        }
    }
    m_map1.clear();
    m_map2.clear();
}

}  // namespace Database
