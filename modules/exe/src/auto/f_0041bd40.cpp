// c5d-cflags: +/Oy-
#include <string.h>

// src: GUESS (confidence: low)
struct Source_0041bd40
{
    int (*m_pfnRead)(Source_0041bd40* self, void* dst, unsigned int* size);
};

// src: GUESS (confidence: low)
struct BufferedSource_0041bd40
{
    char m_pad00[0x10];
    Source_0041bd40* m_pSource;
    unsigned int m_uPos;
    unsigned int m_uEnd;
    unsigned char m_aBuffer[1];
};

// src: GUESS (confidence: low) [0x0041bd40]
int __cdecl BufferedRead_0041bd40(BufferedSource_0041bd40* s, void* dst, unsigned int* size)
{
    unsigned int n = s->m_uEnd - s->m_uPos;
    if (n == 0)
        return s->m_pSource->m_pfnRead(s->m_pSource, dst, size);
    if (n > *size)
        n = *size;
    memcpy(dst, s->m_aBuffer + s->m_uPos, n);
    s->m_uPos += n;
    *size = n;
    return 0;
}
