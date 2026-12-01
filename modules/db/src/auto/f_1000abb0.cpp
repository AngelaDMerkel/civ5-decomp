// c5d-cflags: -/GL
#include "XmlParser_1000b080.h"

XmlNode_1000b080* XmlDocument_1000b080::ParseElement(char*& text)
{
    XmlNode_1000b080* element = new (m_pool.Alloc(sizeof(XmlNode_1000b080))) XmlNode_1000b080(1);

    char* name = text;
    SkipChars_1000b080<g_xmlNodeName_10078d60>(text);
    if (text == name) {
        return 0;
    }
    element->SetName(name, text - name);

    SkipChars_1000b080<g_xmlWhitespace_10078c60>(text);
    ParseAttributes(text, element);

    if (*text == '>') {
        ++text;
        ParseContents(text, element);
    } else if (*text == '/') {
        ++text;
        if (*text != '>') {
            return 0;
        }
        ++text;
    } else {
        return 0;
    }
    return element;
}
