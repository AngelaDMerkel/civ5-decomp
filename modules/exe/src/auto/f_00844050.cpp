#include <new>

// src: GUESS (confidence: low)
struct RefCounted_00844050 {
    void* m_pVtable;
    // src: GUESS (confidence: low)
    int m_iRefs;     // +0x4
};

// src: GUESS (confidence: low)
struct RefPtr_00844050 {
    // src: GUESS (confidence: low)
    RefCounted_00844050* m_p;

    RefPtr_00844050(const RefPtr_00844050& kOther) : m_p(kOther.m_p)
    {
        if (m_p)
            ++m_p->m_iRefs;
    }
};

// src: GUESS (confidence: low) [0x00844050]
RefPtr_00844050* __stdcall UninitializedFillN_00844050(RefPtr_00844050* pDest, unsigned int uiCount, const RefPtr_00844050& kValue)
{
    unsigned int n = uiCount;
    RefPtr_00844050* pCur = pDest;
    for (; n > 0; --n, ++pCur)
        new (pCur) RefPtr_00844050(kValue);
    return pDest + uiCount;
}
