// c5d-cflags: -/EHsc +/GS- -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/BinaryIO.h"
#include "Database/Connection.h"

// The copy between a connection and a file, as f_100062e0.cpp declares it.
// src: GUESS (confidence: low)
class DatabaseFile_100062e0 {
public:
    // src: GUESS 0x100062e0 (confidence: medium)
    bool LoadOrSave(const char* szFile, Database::Connection* pDB, bool bSave);
};

namespace Database {

// src: EXE [0x10006450]
bool BinaryIO::operator<<(Connection& kConnection)
{
    return ((DatabaseFile_100062e0*)this)->LoadOrSave(m_szFilename, &kConnection, true);
}

}  // namespace Database
