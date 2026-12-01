// c5d-cflags: -/EHsc
#include "Database/Connection.h"
#include "Database/Results.h"

// src: GUESS (confidence: low)
struct ModsDatabase_00408110 {
    unsigned char m_pad[0x3c];
    // src: GUESS (confidence: medium)
    Database::Connection m_db;  // +0x3c

    bool HasActivatedMods();
};

// src: GUESS (confidence: high) [0x00408110]
bool ModsDatabase_00408110::HasActivatedMods()
{
    int iCount = 0;
    Database::Results kResults(0);
    if (m_db.Execute(kResults, "SELECT count(*) from Mods where Activated = 1", -1))
    {
        kResults.Step();
        iCount = kResults.GetInt(0);
    }
    return iCount != 0;
}
