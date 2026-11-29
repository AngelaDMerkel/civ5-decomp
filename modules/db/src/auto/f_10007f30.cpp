// c5d-cflags: -/EHsc -/GL +/GS-
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"
#include "sqlite3_api.h"

namespace Database {

bool Results::GetBool(const char* szColumn) {
    return GetBool(ColumnPosition(szColumn));
}
}  // namespace Database
