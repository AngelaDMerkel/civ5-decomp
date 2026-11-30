// c5d-cflags: -/EHsc
#include "Database/Connection.h"
#include "Database/Results.h"

// src: GUESS (confidence: low)
struct ModsDatabase_00408070 {
    unsigned char m_pad[0x3c];
    // src: GUESS (confidence: medium)
    Database::Connection m_db;  // +0x3c

    bool ActivateMod(const char* szModID, int iVersion);
};

// src: GUESS (confidence: medium) [0x00408070]
bool ModsDatabase_00408070::ActivateMod(const char* szModID, int iVersion)
{
    bool bResult = false;
    Database::Results kResults(0);
    if (m_db.Execute(kResults, "UPDATE Mods Set Activated = 1 WHERE ModID = ? and Version = ?", -1))
    {
        kResults.Bind(1, szModID, false);
        kResults.Bind(2, iVersion);
        kResults.Execute();
        kResults.Reset();
        bResult = true;
    }
    return bResult;
}
