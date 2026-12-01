// c5d-cflags: -/GL -/EHsc +/GS-
// c5d-pch: string
#define CVGAMEDATABASE_API __declspec(dllexport)
#include <sstream>
#include "Database/XMLSerializer.h"
#include "Database/Connection.h"
#include "XmlElement_10076390.h"
#include "Unk_10078b48.h"

// src: GUESS (confidence: low) [0x10001b00]
int FormatBuf_10001b00(char* buf, const char* fmt, ...);

// src: GUESS (confidence: low)
struct XMLSerializer_10071ea0 {
    // src: GUESS (confidence: high) [0x10071ea0]
    void SetError(const char* szError);
    // src: GUESS (confidence: medium) [0x10071580]
    int ClassifyNumberString(const char* szStr, unsigned int uiLen);
};

// src: GUESS (confidence: low)
struct XmlHandle_10072900 {
    int m_pad00;
    void* m_node;

    // src: GUESS 0x1000a4c0 (confidence: medium)
    bool GetAttribute(XmlHandle_10072900& out, const unsigned char* name, unsigned int len);
};

// src: GUESS (confidence: low)
struct TextObj_10072900 {
    // src: GUESS 0x10008de0 (confidence: medium)
    bool GetAsciiString(std::string& out);
    // src: GUESS 0x10009280 (confidence: medium)
    bool GetBool(bool& out);
};

// src: GUESS (confidence: medium)
static inline bool GetAttrString_10072900(XmlElement_10076390& elem, std::string& out, const char* name, unsigned int len) {
    Unk_10078b48 attr;
    if (reinterpret_cast<XmlHandle_10072900&>(elem).GetAttribute(
            reinterpret_cast<XmlHandle_10072900&>(attr),
            reinterpret_cast<const unsigned char*>(name), len)
        && reinterpret_cast<TextObj_10072900&>(attr).GetAsciiString(out)) {
        return true;
    }
    return false;
}

// src: GUESS (confidence: medium)
static inline bool GetAttrBool_10072900(XmlElement_10076390& elem, bool& out, const char* name, unsigned int len) {
    Unk_10078b48 attr;
    if (reinterpret_cast<XmlHandle_10072900&>(elem).GetAttribute(
            reinterpret_cast<XmlHandle_10072900&>(attr),
            reinterpret_cast<const unsigned char*>(name), len)
        && reinterpret_cast<TextObj_10072900&>(attr).GetBool(out)) {
        return true;
    }
    return false;
}

namespace Database {

bool XMLSerializer::ReadTable(XmlElement_10076390* pElement) {
    std::stringstream ss;
    std::string strTableName;
    if (!pElement->GetAttribute(strTableName, "name", 4)) {
        return false;
    }
    ss << "create table " << strTableName << " (";
    XmlElement_10076390 kColumn;
    if (pElement->FirstChild(&kColumn)) {
            {
                std::stringstream ssConstraints("");
                bool bHasNext;
                do {
                    if (!kColumn.Matches("Column", 6)) {
                        const char* szName;
                        unsigned int uiNameLength;
                        kColumn.Text(szName, uiNameLength);
                        char szMessage[256];
                        FormatBuf_10001b00(szMessage, "'Column' expected, got '%.*s'.", uiNameLength, szName);
                        reinterpret_cast<XMLSerializer_10071ea0*>(this)->SetError(szMessage);
                        return false;
                    }
                    std::string strColName;
                    std::string strType("integer");
                    std::string strDefault;
                    std::string strReference;
                    bool bPrimaryKey = false;
                    bool bAutoIncrement = false;
                    bool bUnique = false;
                    bool bNotNull = false;

                    if (!GetAttrString_10072900(kColumn, strColName, "name", 4)) {
                        return false;
                    }
                    GetAttrString_10072900(kColumn, strType, "type", 4);
                    GetAttrBool_10072900(kColumn, bUnique, "unique", 6);
                    GetAttrBool_10072900(kColumn, bNotNull, "notnull", 7);
                    GetAttrBool_10072900(kColumn, bPrimaryKey, "primarykey", 10);
                    GetAttrBool_10072900(kColumn, bAutoIncrement, "autoincrement", 13);
                    GetAttrString_10072900(kColumn, strDefault, "default", 7);
                    GetAttrString_10072900(kColumn, strReference, "reference", 9);

                    ss << "'" << strColName << "' " << strType << " ";
                    if (bPrimaryKey) {
                        ss << "primary key ";
                        if (bAutoIncrement) {
                            ss << "autoincrement ";
                        }
                    }
                    if (bNotNull) {
                        ss << " not null ";
                    }
                    if (bUnique) {
                        ss << "unique ";
                    }
                    if (strDefault.length() != 0) {
                        ss << "default ";
                        if (strType == "boolean") {
                            char c = strDefault.at(0);
                            if (c == 't' || c == 'T') {
                                strDefault = "1";
                            } else {
                                strDefault = "0";
                            }
                        }
                        if (strDefault == "NULL") {
                            ss << "NULL ";
                        } else {
                            switch (reinterpret_cast<XMLSerializer_10071ea0*>(this)->ClassifyNumberString(
                                        strDefault.c_str(), strDefault.size())) {
                            case -1:
                            case 0:
                                ss << "NULL ";
                                break;
                            case 2:
                            case 3:
                                ss << strDefault << " ";
                                break;
                            default:
                                ss << "'" << strDefault << "' ";
                                break;
                            }
                        }
                    }
                    if (strReference.length() != 0) {
                        ssConstraints << ", foreign key (" << strColName << ")";
                        ssConstraints << " references " << strReference;
                    }
                    bHasNext = kColumn.NextSibling(&kColumn);
                    if (bHasNext) {
                        ss << ", ";
                    }
                } while (bHasNext);

                ss << ssConstraints.str();
                ss << ");";
            }

            std::string strSQL = ss.str();
            bool bResult = m_db.Execute(strSQL.c_str(), -1);
            if (!bResult) {
                char szMessage[256];
                FormatBuf_10001b00(szMessage, "In XMLSerializer while building table %s from file %s.",
                    strTableName.c_str(), m_szCurrentFileName);
                m_db.LogMessage(szMessage);
            }
            return bResult;
    } else {
        reinterpret_cast<XMLSerializer_10071ea0*>(this)->SetError("Table contains no 'Column' elements.");
        m_db.LogError(m_szErrorMessage);
    }
    return false;
}

}  // namespace Database
