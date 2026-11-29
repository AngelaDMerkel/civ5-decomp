// c5d-cflags: -/EHsc -/GL +/GS-
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"
#include "sqlite3_api.h"

namespace Database {

float Results::GetFloat(const char* szColumn) {
    int iColumn = ColumnPosition(szColumn);
    return m_Command.stmt ? (float)sqlite3_column_double(m_Command.stmt, iColumn) : 0.0f;
}
}  // namespace Database
