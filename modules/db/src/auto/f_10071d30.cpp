// c5d-cflags: -/EHsc -/GL
#include <string>
#include "Unk_10078b48.h"

// src: GUESS (confidence: low)
struct XmlAttr_10009840;

// The XML node handle (the same 8-byte object Unk_10078b48.h and TextObj_10008480 describe).
// src: GUESS (confidence: low)
struct XmlHandle_1000a4c0
{
    int m_pad00;
    XmlAttr_10009840* m_node;  // +4

    // src: GUESS 0x1000a4c0 (confidence: medium)
    bool GetAttribute(XmlHandle_1000a4c0& out, const unsigned char* name, unsigned int len);
    // Reads the named attribute's value as an ASCII string.
    // src: GUESS 0x10071d30 (confidence: medium)
    bool GetAttributeString(std::string& out, const unsigned char* name, unsigned int len);
};

// src: GUESS (confidence: low)
struct TextObj_10008480 {
    // src: GUESS 0x10008de0 (confidence: medium)
    bool GetAsciiString(std::string& out);
};

bool XmlHandle_1000a4c0::GetAttributeString(std::string& out, const unsigned char* name, unsigned int len)
{
    Unk_10078b48 attr;
    if (GetAttribute(reinterpret_cast<XmlHandle_1000a4c0&>(attr), name, len)
        && reinterpret_cast<TextObj_10008480&>(attr).GetAsciiString(out)) {
        return true;
    }
    return false;
}
