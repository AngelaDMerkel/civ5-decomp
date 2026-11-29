// c5d-cflags: -/EHsc +/GS- -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"

namespace Database {

// src: EXE [0x10004500]
void Connection::CommitTransaction()
{
    Execute("COMMIT", -1);
}

}  // namespace Database
