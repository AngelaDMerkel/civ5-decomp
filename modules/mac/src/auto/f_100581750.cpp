#include "CvDLLUtility.h"

// src: EXE 0x100581750
void CvDLLUtility::Destroy()
{
    if (m_referenceCount != 1)
        --m_referenceCount;
}
