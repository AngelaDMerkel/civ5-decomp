// c5d-cflags: -/EHsc -/GL +/GS-
// c5d-pch: string
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"
#include "sqlite3_api.h"

namespace Database {

void Results::HashColumnPositions() {
    m_columnPositions.clear();
    for (int i = 0; i < (m_Command.stmt ? sqlite3_column_count(m_Command.stmt) : 0); ++i) {
        std::string strName(m_Command.stmt ? sqlite3_column_name(m_Command.stmt, i) : 0);
        m_columnPositions[strName] = i;
    }
}

}  // namespace Database
