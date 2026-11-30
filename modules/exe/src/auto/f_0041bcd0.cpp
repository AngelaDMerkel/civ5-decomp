// c5d-cflags: +/Oy-

// src: GUESS (confidence: low)
struct DataSource_0041bcd0 {
    // src: GUESS (confidence: low)
    int (__cdecl* m_pfnRead)(DataSource_0041bcd0* pSource, unsigned char* pBuffer, unsigned int* puiSize);
};

// src: GUESS (confidence: low)
struct BufferedSource_0041bcd0 {
    unsigned char m_pad0[0x10];
    // src: GUESS (confidence: low)
    DataSource_0041bcd0* m_pSource;    // +0x10
    // src: GUESS (confidence: low)
    unsigned int m_uiPos;              // +0x14
    // src: GUESS (confidence: low)
    unsigned int m_uiEnd;              // +0x18
    // src: GUESS (confidence: low)
    unsigned char m_abBuffer[0x4000];  // +0x1c
};

// src: GUESS (confidence: low) [0x0041bcd0]
int __cdecl PeekBuffered_0041bcd0(BufferedSource_0041bcd0* pSource, const unsigned char** ppData, unsigned int* puiSize)
{
    int iResult = 0;
    unsigned int uiAvailable = pSource->m_uiEnd - pSource->m_uiPos;
    if (uiAvailable == 0 && *puiSize > 0)
    {
        pSource->m_uiPos = 0;
        if (*puiSize > sizeof(pSource->m_abBuffer))
            *puiSize = sizeof(pSource->m_abBuffer);
        iResult = pSource->m_pSource->m_pfnRead(pSource->m_pSource, pSource->m_abBuffer, puiSize);
        uiAvailable = *puiSize;
        pSource->m_uiEnd = uiAvailable;
    }
    if (uiAvailable < *puiSize)
        *puiSize = uiAvailable;
    *ppData = &pSource->m_abBuffer[pSource->m_uiPos];
    return iResult;
}
