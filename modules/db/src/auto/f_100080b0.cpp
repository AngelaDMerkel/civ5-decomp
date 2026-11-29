// c5d-cflags: -/EHsc -/GL +/GS-
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"
#include "sqlite3_api.h"

namespace Database {

void Results::GetValue(const char* szColumn, __int64& iValue) {
    int iColumn = ColumnPosition(szColumn);
    iValue = m_Command.stmt != 0 ? sqlite3_column_int64(m_Command.stmt, iColumn) : 0;
}
}  // namespace Database
