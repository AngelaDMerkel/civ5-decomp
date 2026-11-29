// c5d-cflags: -/EHsc -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"

// src: GUESS 0x100013d0 (confidence: high)
void ConfigureSqlite_100013d0();
extern "C" int sqlite3_initialize(void);
// src: GUESS (confidence: low)
extern "C" bool g_bSqliteReady_1061b6c0;

namespace Database {

Connection::Connection(const char* szFileName, int iFlags) : m_pDb(0), m_pLogger(0) {
    if (!g_bSqliteReady_1061b6c0) {
        ConfigureSqlite_100013d0();
        sqlite3_initialize();
    }
    Open(szFileName, iFlags);
}

}  // namespace Database
