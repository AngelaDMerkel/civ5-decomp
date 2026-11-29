// c5d-cflags: -/EHsc +/GS- -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"

namespace Database {

// src: EXE [0x100044f0]
void Connection::BeginExclusiveTransaction()
{
    Execute("BEGIN EXCLUSIVE TRANSACTION", -1);
}

}  // namespace Database
