#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Results.h"

namespace Database {

const char* Results::ColumnTypeName(int iColumn) {
    switch (ColumnType(iColumn)) {
    case CT_NONE:
        return "null";
    case CT_INTEGER:
        return "integer";
    case CT_FLOAT:
        return "float";
    case CT_TEXT:
        return "text";
    case CT_BOOL:
        return "boolean";
    }
    return 0;
}

}  // namespace Database
