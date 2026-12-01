// c5d-cflags: -/GL -/EHsc +/GS-
#define CVGAMEDATABASE_API __declspec(dllexport)
#include "Database/XMLSerializer.h"
#include "Database/Connection.h"
#include "Database/ResultsCache.h"
#include "XmlElement_10076390.h"

// src: GUESS (confidence: low) [0x10001b00]
int FormatBuf_10001b00(char* buf, const char* fmt, ...);

// src: GUESS (confidence: low)
struct XMLSerializer_10071ea0 {
    // src: GUESS (confidence: high) [0x10071ea0]
    void SetError(const char* szError);
};

namespace Database {

bool XMLSerializer::ReadTableData(XmlElement_10076390* pTable, ResultsCache& kCache) {
    const char* szTable;
    unsigned int uiTableLength;
    char szMessage[256];
    pTable->Name(&szTable, &uiTableLength);

    XmlElement_10076390 kRow;
    if (pTable->FirstChild(&kRow)) {
        do {
            bool bOK;
            if (kRow.Matches("Row", 3)) {
                bOK = ReadRow(&kRow, kCache, szTable, uiTableLength, 0);
            } else if (kRow.Matches("Delete", 6)) {
                bOK = ReadDelete(&kRow, kCache, szTable, uiTableLength);
            } else if (kRow.Matches("Update", 6)) {
                bOK = ReadUpdate(&kRow, kCache, szTable, uiTableLength);
            } else if (kRow.Matches("Replace", 7)) {
                bOK = ReadRow(&kRow, kCache, szTable, uiTableLength, 3);
            } else if (kRow.Matches("InsertOrIgnore", 14)) {
                bOK = ReadRow(&kRow, kCache, szTable, uiTableLength, 2);
            } else if (kRow.Matches("InsertOrAbort", 13)) {
                bOK = ReadRow(&kRow, kCache, szTable, uiTableLength, 1);
            } else {
                const char* szName;
                unsigned int uiNameLength;
                kRow.Text(szName, uiNameLength);
                FormatBuf_10001b00(szMessage, "'Row' or 'Delete' expected, got '%.*s'.", uiNameLength, szName);
                reinterpret_cast<XMLSerializer_10071ea0*>(this)->SetError(szMessage);
                m_db.LogError(m_szErrorMessage);
                bOK = false;
            }
            if (!bOK) {
                int iError = m_db.ErrorCode();
                if (iError != 0 && iError != 101) {
                    reinterpret_cast<XMLSerializer_10071ea0*>(this)->SetError(m_db.ErrorMessage());
                    FormatBuf_10001b00(szMessage, "In XMLSerializer while updating table %.*s from file %s.",
                        uiTableLength, szTable, m_szCurrentFileName);
                    m_db.LogMessage(szMessage);
                }
                return false;
            }
        } while (kRow.NextSibling(&kRow));
    }
    return true;
}

}  // namespace Database
