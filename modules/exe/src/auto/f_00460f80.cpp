#include <wchar.h>
#include "FStringW.h"

int FStringW::ReverseFind(wchar_t ch, int iEnd)
{
    if (iEnd == -1)
        iEnd = GetLength();
    if (iEnd > GetLength() || iEnd < 0)
        return -1;
    wchar_t chSaved = m_pszData[iEnd];
    m_pszData[iEnd] = 0;
    const wchar_t* pFound = wcsrchr(m_pszData, ch);
    m_pszData[iEnd] = chSaved;
    if (pFound == 0)
        return -1;
    return (int)(pFound - m_pszData);
}
