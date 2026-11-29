// c5d-cflags: -/EHsc +/GS- -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"

namespace Database {

// src: EXE [0x100044e0]
void Connection::BeginImmediateTransaction()
{
    Execute("BEGIN IMMEDIATE TRANSACTION", -1);
}

}  // namespace Database
