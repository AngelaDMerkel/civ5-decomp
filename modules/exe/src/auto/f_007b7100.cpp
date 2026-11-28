#include <windows.h>

// One string in a string-table resource block: a length, then that many WCHARs.
// src: GUESS (confidence: medium)
struct StringResourceImage_007b7100 {
    WORD nLength;
};

// Finds string (id & 15) in the string-table block hResource; null when it is
// missing or empty.
// src: GUESS 0x007b7100 (confidence: medium)
const StringResourceImage_007b7100* GetStringResourceImage_007b7100(HINSTANCE hInstance, HRSRC hResource, UINT id)
{
    HGLOBAL hGlobal = LoadResource(hInstance, hResource);
    if (hGlobal == 0) {
        return 0;
    }
    const StringResourceImage_007b7100* pImage =
        (const StringResourceImage_007b7100*)LockResource(hGlobal);
    if (pImage == 0) {
        return 0;
    }
    DWORD dwSize = SizeofResource(hInstance, hResource);
    const StringResourceImage_007b7100* pEnd =
        (const StringResourceImage_007b7100*)((const BYTE*)pImage + dwSize);
    UINT iIndex = id & 0xf;
    while (iIndex > 0 && pImage < pEnd) {
        pImage = (const StringResourceImage_007b7100*)((const BYTE*)pImage
            + sizeof(StringResourceImage_007b7100) + pImage->nLength * sizeof(WCHAR));
        --iIndex;
    }
    if (pImage >= pEnd) {
        return 0;
    }
    if (pImage->nLength == 0) {
        return 0;
    }
    return pImage;
}
