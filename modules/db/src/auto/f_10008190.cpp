// c5d-cflags: -/EHsc -/GL +/GS-
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"
#include "sqlite3_api.h"

namespace Database {

void Results::GetValue(const char* szColumn, const char*& szValue) {
    int iColumn = ColumnPosition(szColumn);
    szValue = m_Command.stmt != 0 ? (const char*)sqlite3_column_text(m_Command.stmt, iColumn) : 0;
}
}  // namespace Database
