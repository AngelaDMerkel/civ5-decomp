// c5d-cflags: -/GL -/EHsc +/GS-
// c5d-pch: string
#define CVGAMEDATABASE_API __declspec(dllexport)
#include <string.h>
#include "Database/XMLSerializer.h"
#include "Database/Connection.h"
#include "Database/Results.h"
#include "XmlElement_10076390.h"

// src: GUESS (confidence: high) [0x10001b20]
int Sprintf512_10001b20(char* dst, const char* fmt, ...);

// src: GUESS (confidence: low)
struct XMLSerializer_10071ea0 {
    // src: GUESS (confidence: high) [0x10071ea0]
    void SetError(const char* szError);
};

namespace Database {

bool XMLSerializer::ReadDeleteMissingReferences(XmlElement_10076390* pElement) {
    std::string strTable;
    std::string strColumn;
    if (!pElement->GetAttribute(strTable, "table", 5)) {
        Sprintf512_10001b20(m_szErrorMessage, "Database::XMLSerializer (%s): %s", m_szCurrentFileName,
            "'table' attribute expected.");
        return false;
    }
    if (!pElement->GetAttribute(strColumn, "column", 6)) {
        reinterpret_cast<XMLSerializer_10071ea0*>(this)->SetError("'column' attribute expected.");
        return false;
    }

    Results kTables;
    if (!m_db.Execute(kTables, "select name from sqlite_master where type = 'table'", -1)) {
        return false;
    }
    m_db.BeginTransaction();
    while (kTables.Step()) {
        const char* szTableName = kTables.GetText(0);
        char szSQL[512] = "";
        Sprintf512_10001b20(szSQL, "pragma foreign_key_list(%s);", szTableName);
        Results kKeys;
        if (!m_db.Execute(kKeys, szSQL, -1)) {
            return false;
        }
        while (kKeys.Step()) {
            const char* szTo = kKeys.GetText(2);
            const char* szToColumn = kKeys.GetText(4);
            if (_stricmp(strTable.c_str(), szTo) == 0 && _stricmp(strColumn.c_str(), szToColumn) == 0) {
                const char* szFrom = kKeys.GetText(3);
                char szDelete[512] = "";
                Sprintf512_10001b20(szDelete, "DELETE FROM %s WHERE %s NOT IN (SELECT %s FROM %s)", szTableName,
                    szFrom, szToColumn, strTable.c_str());
                if (!m_db.Execute(szDelete, -1)) {
                    m_db.RollbackTransaction();
                    return false;
                }
            }
        }
    }
    m_db.EndTransaction();
    return true;
}

}  // namespace Database
