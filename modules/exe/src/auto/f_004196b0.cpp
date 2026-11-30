// c5d-cflags: -/GL +/Oy- -/EHsc
// c5d-pch: string
#include <string>
#include <new>

// src: GUESS (confidence: low)
struct WideStringArray_004196b0 {
    // src: GUESS (confidence: low)
    std::wstring* m_pStrings;       // +0x0
    // src: GUESS (confidence: low)
    unsigned int m_uiNumStrings;    // +0x4
};

// src: GUESS (confidence: low) [0x004196b0]
void __stdcall CopyConstructStrings_004196b0(WideStringArray_004196b0* pDest, const WideStringArray_004196b0* pSource)
{
    pDest->m_uiNumStrings = pSource->m_uiNumStrings;
    for (unsigned int i = 0; i < pDest->m_uiNumStrings; ++i)
    {
        new (&pDest->m_pStrings[i]) std::wstring(pSource->m_pStrings[i]);
    }
}
