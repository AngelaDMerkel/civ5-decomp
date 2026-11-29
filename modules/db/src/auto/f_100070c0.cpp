#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"
#include "sqlite3_api.h"

namespace Database {

bool Results::GetBool(int iColumn) {
    switch (ColumnType(iColumn)) {
    case CT_INTEGER:
    case CT_BOOL:
        return (m_Command.stmt ? sqlite3_column_int(m_Command.stmt, iColumn) : 0) ? true : false;
    case CT_TEXT: {
        const char* szValue = m_Command.stmt ? (const char*)sqlite3_column_text(m_Command.stmt, iColumn) : 0;
        if (szValue[0] == 't' || szValue[0] == 'T') {
            return true;
        }
        break;
    }
    }
    return false;
}

}  // namespace Database
