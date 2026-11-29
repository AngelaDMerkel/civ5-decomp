#include <string.h>

// Index of the first character of szText at or after iStart that is in szChars, or -1.
// src: GUESS 0x0045f870 (confidence: medium)
int FindFirstOf_0045f870(const char* szText, const char* szChars, int iStart)
{
    int iLength = szText != 0 ? (int)strlen(szText) : 0;
    if (iStart < iLength && iStart >= 0) {
        const char* pFound = strpbrk(szText + iStart, szChars);
        if (pFound != 0) {
            return (int)(pFound - szText);
        }
    }
    return -1;
}
