// c5d-cflags: -/EHsc +/GS- -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"

namespace Database {

// src: EXE [0x100044c0]
void Connection::RollbackTransaction()
{
    Execute("ROLLBACK;", -1);
}

}  // namespace Database
