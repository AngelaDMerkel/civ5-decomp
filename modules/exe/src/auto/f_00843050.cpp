// An intrusively counted object: virtual deleting destructor first, count at +4.
// src: GUESS (confidence: low)
class RefCounted_00843050 {
public:
    virtual ~RefCounted_00843050();

    // src: GUESS (confidence: medium)
    int m_iRefCount;   // +4
};

// A smart pointer to a RefCounted_00843050.
// src: GUESS (confidence: low)
class RefPtr_00843050 {
public:
    RefPtr_00843050& operator=(const RefPtr_00843050& kOther)
    {
        if (m_p != kOther.m_p) {
            if (kOther.m_p != 0) {
                ++kOther.m_p->m_iRefCount;
            }
            RefCounted_00843050* pOld = m_p;
            if (pOld != 0) {
                --pOld->m_iRefCount;
                if (pOld->m_iRefCount <= 0) {
                    delete pOld;
                }
            }
            m_p = kOther.m_p;
        }
        return *this;
    }

private:
    RefCounted_00843050* m_p;
};

// Assigns kValue to every pointer in [pFirst, pLast).
// src: GUESS 0x00843050 (confidence: medium)
void FillRefPtrs_00843050(RefPtr_00843050* pFirst, RefPtr_00843050* pLast, const RefPtr_00843050& kValue)
{
    for (; pFirst != pLast; ++pFirst) {
        *pFirst = kValue;
    }
}
