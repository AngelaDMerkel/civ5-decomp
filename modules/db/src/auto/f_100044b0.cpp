// c5d-cflags: -/EHsc +/GS- -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"

namespace Database {

// src: EXE [0x100044b0]
void Connection::EndTransaction()
{
    Execute("RELEASE _;", -1);
}

}  // namespace Database
