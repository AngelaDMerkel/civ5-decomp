// c5d-cflags: -/arch:SSE2 +/arch:SSE
#include <windows.h>

// src: GUESS (confidence: low)
struct GlyphFont_004d7550
{
    char m_pad0[0x208];
    // src: GUESS (confidence: medium)
    HDC m_hDC;
    char m_pad20c[4];
    // src: GUESS (confidence: low)
    DWORD m_dwLanguageFlags;

    UINT GetGlyphIndex(wchar_t ch);
};

// src: GUESS (confidence: medium)
UINT GlyphFont_004d7550::GetGlyphIndex(wchar_t ch)
{
    wchar_t text[2];
    WORD glyphs[2];
    UINT order[2];
    int dx[2];
    text[0] = ch;
    GCP_RESULTSW results;
    memset(&results, 0, sizeof(results));
    text[1] = 0;
    results.lStructSize = sizeof(results);
    results.lpOrder = order;
    results.lpDx = dx;
    results.lpClass = (LPSTR)&ch;
    results.lpGlyphs = (LPWSTR)glyphs;
    results.nGlyphs = 1;
    GetCharacterPlacementW(m_hDC, text, 1, 0, &results, (m_dwLanguageFlags & 0x13a) | GCP_CLASSIN);
    return glyphs[0];
}
