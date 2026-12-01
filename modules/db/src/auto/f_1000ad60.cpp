// c5d-cflags: -/GL
#include "XmlParser_1000b080.h"

XmlNode_1000b080* XmlDocument_1000b080::ParseNode(char*& text)
{
    switch (text[0]) {
    default:
        return ParseElement(text);
    case '?':
        ++text;
        if ((text[0] == 'x' || text[0] == 'X') && (text[1] == 'm' || text[1] == 'M') &&
            (text[2] == 'l' || text[2] == 'L') && g_xmlWhitespace_10078c60[(unsigned char)text[3]]) {
            text += 4;
            return SkipXmlDeclaration(text);
        }
        return SkipProcessingInstruction(text);
    case '!':
        switch (text[1]) {
        case '-':
            if (text[2] == '-') {
                text += 3;
                return SkipComment(text);
            }
            break;
        case '[':
            if (text[2] == 'C' && text[3] == 'D' && text[4] == 'A' && text[5] == 'T' && text[6] == 'A' &&
                text[7] == '[') {
                text += 8;
                return SkipCData(text);
            }
            break;
        case 'D':
            if (text[2] == 'O' && text[3] == 'C' && text[4] == 'T' && text[5] == 'Y' && text[6] == 'P' &&
                text[7] == 'E' && g_xmlWhitespace_10078c60[(unsigned char)text[8]]) {
                text += 9;
                return SkipDoctype(text);
            }
            break;
        }
        ++text;
        while (*text != '>') {
            if (*text == 0) {
                return 0;
            }
            ++text;
        }
        ++text;
        return 0;
    }
}
