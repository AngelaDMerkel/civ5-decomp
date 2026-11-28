// c5d-cflags: -/EHsc +/GS- -/GL
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/Connection.h"
#include "sqlite3_api.h"

// The connection's sqlite handle, as f_10001380.cpp declares it.
// src: GUESS (confidence: low)
class Host_10001380 {
public:
    // src: GUESS 0x10001380 (confidence: low)
    int GetField0() const;

    // src: GUESS (confidence: low)
    int m_field00;
};

// src: GUESS (confidence: low)
class DatabaseFile_100063c0 {
public:
    // Replaces pDB's contents with the database in the file m_szFile.
    // src: GUESS 0x100063c0 (confidence: medium)
    bool Load(Database::Connection* pDB);

    // src: GUESS (confidence: medium)
    const char* m_szFile;   // +0x00
};

bool DatabaseFile_100063c0::Load(Database::Connection* pDB) {
    const char* szFile = m_szFile;
    sqlite3* pInMemory = (sqlite3*)((const Host_10001380*)pDB)->GetField0();
    sqlite3* pFile;
    int rc = sqlite3_open(szFile, &pFile);
    if (rc == 0) {
        sqlite3_backup* pBackup = sqlite3_backup_init(pInMemory, "main", pFile, "main");
        if (pBackup != 0) {
            sqlite3_backup_step(pBackup, -1);
            sqlite3_backup_finish(pBackup);
        }
        rc = sqlite3_errcode(pInMemory);
    }
    sqlite3_close(pFile);
    if (rc != 0) {
        pDB->LogError("Failed to Load database.");
    }
    return rc == 0;
}
