// c5d-cflags: -/EHsc +/GS-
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
class DatabaseFile_100062e0 {
public:
    // Copies the whole database between pDB and the file szFile with the sqlite
    // backup API: into the file when bSave, out of it otherwise.
    // src: GUESS 0x100062e0 (confidence: medium)
    bool LoadOrSave(const char* szFile, Database::Connection* pDB, bool bSave);
};

bool DatabaseFile_100062e0::LoadOrSave(const char* szFile, Database::Connection* pDB, bool bSave) {
    sqlite3* pInMemory = (sqlite3*)((const Host_10001380*)pDB)->GetField0();
    sqlite3* pFile;
    int rc = sqlite3_open(szFile, &pFile);
    if (rc == 0) {
        sqlite3* pFrom = bSave ? pInMemory : pFile;
        sqlite3* pTo = bSave ? pFile : pInMemory;
        sqlite3_backup* pBackup = sqlite3_backup_init(pTo, "main", pFrom, "main");
        if (pBackup != 0) {
            sqlite3_backup_step(pBackup, -1);
            sqlite3_backup_finish(pBackup);
        }
        rc = sqlite3_errcode(pTo);
    }
    sqlite3_close(pFile);
    if (rc != 0) {
        if (bSave) {
            pDB->LogError("Failed to Save database.");
        } else {
            pDB->LogError("Failed to Load database.");
        }
    }
    return rc == 0;
}
