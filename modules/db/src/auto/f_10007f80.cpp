// c5d-cflags: -/EHsc -/GL +/GS-
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"
#include "sqlite3_api.h"

namespace Database {

__int64 Results::GetInt64(const char* szColumn) {
    int iColumn = ColumnPosition(szColumn);
    if (m_Command.stmt != 0)
        return sqlite3_column_int64(m_Command.stmt, iColumn);
    return 0;
}
}  // namespace Database
