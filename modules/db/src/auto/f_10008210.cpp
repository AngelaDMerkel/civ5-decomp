// c5d-cflags: -/EHsc -/GL +/GS-
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"
#include "sqlite3_api.h"

namespace Database {

bool Results::HasColumn(const char* szColumn) {
    return ColumnPosition(szColumn) != -1;
}
}  // namespace Database
