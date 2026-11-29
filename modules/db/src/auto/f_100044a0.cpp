// c5d-cflags: -/EHsc +/GS- -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"

namespace Database {

// src: EXE [0x100044a0]
void Connection::BeginTransaction()
{
    Execute("SAVEPOINT _;", -1);
}

}  // namespace Database
