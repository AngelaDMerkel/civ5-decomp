// The XML reader's in-place text decoder: skips characters that need no rewriting, then
// copies the rest down while expanding &amp; &apos; &quot; &gt; &lt; and &#..; / &#x..;
// references. Each copy differs only in its two 256-entry character-class tables.
// (0x10009aa0 and 0x10009cd0 are the same routine compiled with loops left unrotated;
// they don't come out of this source yet.)
#pragma once

// src: GUESS 0x10008c60 (confidence: medium)
bool EncodeUtf8_10008c60(char*& dst, unsigned int cp);

// Digit values for '0'-'9', 'a'-'f' and 'A'-'F'; 0xff for anything else.
// src: GUESS (confidence: medium)
extern const unsigned char g_xmlDigitValue_10079660[256];

// src: GUESS (confidence: medium)
template<const unsigned char* kContinue, const unsigned char* kPlain>
char* SkipAndExpandCharRefs(char*& text)
{
    char* tmp = text;
    while (kPlain[(unsigned char)*tmp]) {
        ++tmp;
    }
    text = tmp;
    char* src = text;
    char* dest = src;
    while (kContinue[(unsigned char)*src]) {
        if (src[0] == '&') {
            switch (src[1]) {
            case 'a':
                if (src[2] == 'm' && src[3] == 'p' && src[4] == ';') {
                    *dest = '&';
                    ++dest;
                    src += 5;
                    continue;
                }
                if (src[2] == 'p' && src[3] == 'o' && src[4] == 's' && src[5] == ';') {
                    *dest = '\'';
                    ++dest;
                    src += 6;
                    continue;
                }
                break;
            case 'q':
                if (src[2] == 'u' && src[3] == 'o' && src[4] == 't' && src[5] == ';') {
                    *dest = '"';
                    ++dest;
                    src += 6;
                    continue;
                }
                break;
            case 'g':
                if (src[2] == 't' && src[3] == ';') {
                    *dest = '>';
                    ++dest;
                    src += 4;
                    continue;
                }
                break;
            case 'l':
                if (src[2] == 't' && src[3] == ';') {
                    *dest = '<';
                    ++dest;
                    src += 4;
                    continue;
                }
                break;
            case '#':
                if (src[2] == 'x') {
                    unsigned int code = 0;
                    src += 3;
                    while (1) {
                        unsigned char digit = g_xmlDigitValue_10079660[(unsigned char)*src];
                        if (digit == 0xff) {
                            break;
                        }
                        code = code * 16 + digit;
                        ++src;
                    }
                    EncodeUtf8_10008c60(dest, code);
                } else {
                    unsigned int code = 0;
                    src += 2;
                    while (1) {
                        unsigned char digit = g_xmlDigitValue_10079660[(unsigned char)*src];
                        if (digit == 0xff) {
                            break;
                        }
                        code = code * 10 + digit;
                        ++src;
                    }
                    EncodeUtf8_10008c60(dest, code);
                }
                if (*src == ';') {
                    ++src;
                } else {
                    return 0;
                }
                continue;
            default:
                break;
            }
        }
        *dest++ = *src++;
    }
    text = src;
    return dest;
}
