// c5d-cflags: -/EHsc +/GS- -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"

namespace Database {

// src: EXE [0x100044d0]
void Connection::BeginDeferredTransaction()
{
    Execute("BEGIN DEFERRED TRANSACTION", -1);
}

}  // namespace Database
