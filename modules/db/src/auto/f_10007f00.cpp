// c5d-cflags: -/EHsc -/GL +/GS-
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"
#include "sqlite3_api.h"

namespace Database {

const wchar_t* Results::GetText16(const char* szColumn) {
    int iColumn = ColumnPosition(szColumn);
    if (m_Command.stmt != 0)
        return (const wchar_t*)sqlite3_column_text16(m_Command.stmt, iColumn);
    return 0;
}
}  // namespace Database
