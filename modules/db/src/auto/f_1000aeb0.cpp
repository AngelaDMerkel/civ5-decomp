// c5d-cflags: -/GL
#include "XmlParser_1000b080.h"

bool XmlDocument_1000b080::ParseContents(char*& text, XmlNode_1000b080* node)
{
    for (;;) {
        SkipChars_1000b080<g_xmlWhitespace_10078c60>(text);
        char next = *text;
    after_data_node:
        switch (next) {
        case '<':
            if (text[1] == '/') {
                text += 2;
                SkipChars_1000b080<g_xmlNodeName_10078d60>(text);
                SkipChars_1000b080<g_xmlWhitespace_10078c60>(text);
                if (*text != '>') {
                    return false;
                }
                ++text;
                return true;
            } else {
                ++text;
                if (XmlNode_1000b080* child = ParseNode(text)) {
                    node->AppendNode(child);
                }
            }
            break;
        case 0:
            return false;
        default: {
            char* value = text;
            char* end = SkipAndExpandCharRefs<g_xmlCharClass_10079360, g_xmlCharClass_10079560>(text);
            while (g_xmlWhitespace_10078c60[(unsigned char)end[-1]]) {
                --end;
            }
            const char* current = node->m_value ? node->m_value : (const char*)g_empty_1061b6e4;
            if (*current == 0) {
                node->SetValue(value, end - value);
            }
            next = *text;
            goto after_data_node;
        }
        }
    }
}
