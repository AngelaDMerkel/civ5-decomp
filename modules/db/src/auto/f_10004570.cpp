// c5d-cflags: -/EHsc +/GS- -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"

// src: GUESS 0x10001b00 (confidence: high)
int FormatBuf_10001b00(char* dst, const char* fmt, ...);

namespace Database {

bool Connection::RollbackToSavePoint(const char* szName) {
    char szSQL[256] = { 0 };
    FormatBuf_10001b00(szSQL, "ROLLBACK TO %s", szName);
    return Execute(szSQL, 256);
}

}  // namespace Database
