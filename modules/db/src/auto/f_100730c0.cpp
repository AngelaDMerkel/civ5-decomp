// c5d-cflags: -/GL -/EHsc +/GS-
// c5d-pch: string
#define CVGAMEDATABASE_API __declspec(dllexport)
#include <sstream>
#include "Database/XMLSerializer.h"
#include "Database/Connection.h"
#include "XmlElement_10076390.h"
#include "Unk_10078b48.h"

// src: GUESS (confidence: high) [0x10001b20]
int Sprintf512_10001b20(char* dst, const char* fmt, ...);

// src: GUESS (confidence: low)
struct XMLSerializer_10071ea0 {
    // src: GUESS (confidence: high) [0x10071ea0]
    void SetError(const char* szError);
};

// src: GUESS (confidence: low)
struct XmlHandle_100730c0 {
    int m_pad00;
    void* m_node;

    // src: GUESS 0x1000a4c0 (confidence: medium)
    bool GetAttribute(XmlHandle_100730c0& out, const unsigned char* name, unsigned int len);
    // src: GUESS 0x1000a570 (confidence: medium)
    bool GetChild(XmlHandle_100730c0& out, const unsigned char* name, unsigned int len);
    // src: GUESS 0x1000a9b0 (confidence: medium)
    bool GetFirstChild(XmlHandle_100730c0& out, const unsigned char* name, unsigned int len);
};

// src: GUESS (confidence: low)
struct TextObj_100730c0 {
    // src: GUESS 0x10008de0 (confidence: medium)
    bool GetAsciiString(std::string& out);
};

// src: GUESS (confidence: medium)
static inline bool GetAttrInline_100730c0(XmlElement_10076390& elem, std::string& out, const char* name, unsigned int len) {
    Unk_10078b48 attr;
    if (reinterpret_cast<XmlHandle_100730c0&>(elem).GetAttribute(
            reinterpret_cast<XmlHandle_100730c0&>(attr),
            reinterpret_cast<const unsigned char*>(name), len)
        && reinterpret_cast<TextObj_100730c0&>(attr).GetAsciiString(out)) {
        return true;
    }
    return false;
}

namespace Database {

bool XMLSerializer::ReadIndex(XmlElement_10076390* pElement) {
    std::string strTable;
    std::string strName;
    if (!pElement->GetAttribute(strName, "name", 4)) {
        Sprintf512_10001b20(m_szErrorMessage, "Database::XMLSerializer (%s): %s", m_szCurrentFileName,
            "'name' is a required attribute of 'Index'.");
        return false;
    }
    if (!pElement->GetAttribute(strTable, "table", 5)) {
        reinterpret_cast<XMLSerializer_10071ea0*>(this)->SetError("'table' is a required attribute of 'Index'.");
        return false;
    }

    XmlElement_10076390 kColumn;
    if (reinterpret_cast<XmlHandle_100730c0*>(pElement)->GetFirstChild(
            reinterpret_cast<XmlHandle_100730c0&>(kColumn),
            reinterpret_cast<const unsigned char*>("Column"), 6)) {
        std::stringstream ss;
        ss << "CREATE INDEX IF NOT EXISTS '" << strName << "' on " << strTable << " (";
        bool bHasNext;
        do {
            std::string strColName;
            std::string strSort;
            if (!GetAttrInline_100730c0(kColumn, strColName, "name", 4)) {
                reinterpret_cast<XMLSerializer_10071ea0*>(this)->SetError("'Column' element inside of 'Index' requires 'name' attribute.");
                return false;
            }
            ss << strColName;
            if (GetAttrInline_100730c0(kColumn, strSort, "sort", 4)) {
                ss << " " << strSort;
            }
            bHasNext = reinterpret_cast<XmlHandle_100730c0&>(kColumn).GetChild(
                reinterpret_cast<XmlHandle_100730c0&>(kColumn),
                reinterpret_cast<const unsigned char*>("Column"), 6);
            if (bHasNext) {
                ss << ", ";
            }
        } while (bHasNext);

        ss << "); ";
        std::string strSQL = ss.str();
        if (!m_db.Execute(strSQL.c_str(), strSQL.length())) {
            reinterpret_cast<XMLSerializer_10071ea0*>(this)->SetError("A database error occurred while creating an index.");
            return false;
        }
        return true;
    } else {
        reinterpret_cast<XMLSerializer_10071ea0*>(this)->SetError("'Index' requires at least 1 child 'Column' element.");
    }
    return false;
}

}  // namespace Database
