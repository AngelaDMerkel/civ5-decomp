// c5d-cflags: -/GL
#include "XmlParser_1000b080.h"

bool XmlDocument_1000b080::Parse(char* text)
{
    for (XmlNode_1000b080* node = m_firstNode; node; node = node->m_nextSibling) {
        node->m_parent = 0;
    }
    m_firstNode = 0;
    for (XmlAttribute_1000b080* attribute = m_firstAttribute; attribute; attribute = attribute->m_next) {
        attribute->m_parent = 0;
    }
    m_firstAttribute = 0;

    if ((unsigned char)text[0] == 0xef && (unsigned char)text[1] == 0xbb && (unsigned char)text[2] == 0xbf) {
        text += 3;
    }
    for (;;) {
        SkipChars_1000b080<g_xmlWhitespace_10078c60>(text);
        if (*text == 0) {
            return true;
        }
        if (*text != '<') {
            return false;
        }
        ++text;
        if (XmlNode_1000b080* node = ParseNode(text)) {
            AppendNode(node);
        }
    }
}
