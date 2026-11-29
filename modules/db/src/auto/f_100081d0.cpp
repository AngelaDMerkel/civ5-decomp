// c5d-cflags: -/EHsc -/GL +/GS-
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"
#include "sqlite3_api.h"

namespace Database {

void Results::GetValue(const char* szColumn, const wchar_t*& wszValue) {
    int iColumn = ColumnPosition(szColumn);
    wszValue = m_Command.stmt != 0 ? (const wchar_t*)sqlite3_column_text16(m_Command.stmt, iColumn) : 0;
}
}  // namespace Database
