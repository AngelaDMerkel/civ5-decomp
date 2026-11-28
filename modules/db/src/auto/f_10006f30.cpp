// c5d-cflags: -/EHsc +/GS- -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"
#include "Database/Results.h"
#include "sqlite3_api.h"

// src: GUESS 0x10001b20 (confidence: high)
int FormatBuf_10001b20(char* dst, const char* fmt, ...);

namespace Database {

bool Results::TryExecute() {
    if (m_Command.connection == 0 || m_Command.stmt == 0) {
        return false;
    }
    int rc = sqlite3_step(m_Command.stmt);
    if (rc != 101 && rc != 4 && rc != 19) {
        if (rc == 100) {
            m_Command.connection->LogWarning("A row was returned during an Execute command.");
        } else {
            m_Command.connection->LogError(m_Command.connection->ErrorMessage());
        }
        char szMessage[512];
        FormatBuf_10001b20(szMessage, "While executing - '%s'", sqlite3_sql(m_Command.stmt));
        m_Command.connection->LogMessage(szMessage);
    }
    return rc == 101 || rc == 4 || rc == 19;
}

}  // namespace Database
