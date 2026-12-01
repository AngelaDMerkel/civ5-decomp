// c5d-vtable: 0x10081ef0
#pragma once
#include <string>
#include "Unk_10078b54.h"
#include "XmlDoc_1000afe0.h"

// A handle on one element of a parsed XML document (vtable 0x10081ef0; the same class as
// Unk_10081ef0, whose out-of-line constructor is 0x10071510). Copying a handle into
// another moves it to the first child or the next sibling.
// src: GUESS (confidence: medium)
class XmlElement_10076390 : public Unk_10078b54 {
public:
    XmlElement_10076390() {}

    // True when the element's name is szName (uiLength characters).
    // src: GUESS 0x100084f0 (confidence: medium)
    bool Matches(const char* szName, const unsigned int& uiLength);
    // src: GUESS 0x1000a990 (confidence: medium)
    bool FirstChild(XmlElement_10076390* pOut);
    // src: GUESS 0x1000a550 (confidence: medium)
    bool NextSibling(XmlElement_10076390* pOut);
    // The element's name.
    // src: GUESS 0x10008280 (confidence: medium)
    bool Name(const char** pszName, unsigned int* puiLength);
    // The value of attribute szName (uiLength characters), if present.
    // src: GUESS 0x10071d30 (confidence: medium)
    bool GetAttribute(std::string& strValue, const char* szName, unsigned int uiLength);
    // The element's text.
    // src: GUESS 0x10008230 (confidence: medium)
    bool Text(const char*& szText, unsigned int& uiLength);
};
