// c5d-cflags: -/EHsc -/GL +/GS-
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"
#include "sqlite3_api.h"

namespace Database {

void Results::GetValue(const char* szColumn, bool& bValue) {
    int iColumn = ColumnPosition(szColumn);
    bValue = (m_Command.stmt != 0 ? sqlite3_column_int(m_Command.stmt, iColumn) : 0) != 0;
}
}  // namespace Database
