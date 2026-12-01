// c5d-cflags: +/GS-
#include <string.h>

extern "C" {
// src: LIB
__declspec(dllimport) int __stdcall GetObjectA(void* h, int c, void* pv);
// src: LIB
__declspec(dllimport) int __stdcall DeleteObject(void* ho);
// src: LIB
__declspec(dllimport) void* __stdcall CreateFontIndirectA(const void* lplf);
}

// src: SDK (LOGFONTA)
struct LogFont_007bcc00
{
    long lfHeight;
    long lfWidth;
    long lfEscapement;
    long lfOrientation;
    long lfWeight;
    unsigned char lfItalic;
    unsigned char lfUnderline;
    unsigned char lfStrikeOut;
    unsigned char lfCharSet;
    unsigned char lfOutPrecision;
    unsigned char lfClipPrecision;
    unsigned char lfQuality;
    unsigned char lfPitchAndFamily;
    char lfFaceName[32];
};

// src: GUESS (confidence: low)
class FontHolder_007bcc00
{
public:
    // src: GUESS (confidence: medium) [0x007bcc00]
    void SetFontWeight(long weight);

    char m_pad[0xac];
    void* m_font; // +0xac
};

void FontHolder_007bcc00::SetFontWeight(long weight)
{
    LogFont_007bcc00 lf;
    memset(&lf, 0, sizeof(lf));
    GetObjectA(m_font, sizeof(lf), &lf);
    DeleteObject(m_font);
    m_font = 0;
    lf.lfWeight = weight;
    m_font = CreateFontIndirectA(&lf);
}
