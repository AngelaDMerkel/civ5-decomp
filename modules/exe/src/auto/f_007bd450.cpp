// c5d-cflags: +/GS-
#include <string.h>
#include "FontHolder_00638ed0.h"

void FontHolder_00638ed0::SetFaceName(const char* faceName)
{
    if (faceName)
    {
        LOGFONTA font;
        memset(&font, 0, sizeof(font));
        GetObjectA(m_font, sizeof(font), &font);
        strncpy_s(font.lfFaceName, LF_FACESIZE, faceName, LF_FACESIZE);
        SetFont(&font);
    }
}
