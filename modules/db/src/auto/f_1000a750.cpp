// c5d-cflags: -/GL
#include "XmlParser_1000b080.h"

bool XmlDocument_1000b080::ParseAttributes(char*& text, XmlNode_1000b080* node)
{
    while (g_xmlAttrName_10078e60[(unsigned char)*text]) {
        char* name = text;
        ++text;
        SkipChars_1000b080<g_xmlAttrName_10078e60>(text);
        if (text == name) {
            return false;
        }

        XmlAttribute_1000b080* attribute =
            new (m_pool.Alloc(sizeof(XmlAttribute_1000b080))) XmlAttribute_1000b080();
        attribute->SetName(name, text - name);
        node->AppendAttribute(attribute);

        SkipChars_1000b080<g_xmlWhitespace_10078c60>(text);
        if (*text != '=') {
            return false;
        }
        ++text;
        SkipChars_1000b080<g_xmlWhitespace_10078c60>(text);

        char quote = *text;
        if (quote != '\'' && quote != '"') {
            return false;
        }
        ++text;

        char* value = text;
        char* end;
        if (quote == '\'') {
            end = ExpandSingleQuoted_10009aa0(text);
        } else {
            end = ExpandDoubleQuoted_10009cd0(text);
        }
        attribute->SetValue(value, end - value);

        if (*text != quote) {
            return false;
        }
        ++text;
        SkipChars_1000b080<g_xmlWhitespace_10078c60>(text);
    }
    return true;
}
