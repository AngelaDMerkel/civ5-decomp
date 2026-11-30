// src: GUESS (confidence: low)
class RefCounted_008430a0
{
public:
    virtual ~RefCounted_008430a0();

    void Release()
    {
        if (--m_iRefs <= 0)
            delete this;
    }

    int m_iRefs;
};

// src: GUESS (confidence: low)
class RefPtr_008430a0
{
public:
    RefPtr_008430a0& operator=(const RefPtr_008430a0& o)
    {
        if (m_p != o.m_p) {
            if (o.m_p)
                ++o.m_p->m_iRefs;
            if (m_p)
                m_p->Release();
            m_p = o.m_p;
        }
        return *this;
    }

    RefCounted_008430a0* m_p;
};

// src: GUESS (confidence: low) [0x008430a0]
RefPtr_008430a0* __cdecl CopyBackward_008430a0(RefPtr_008430a0* first, RefPtr_008430a0* last, RefPtr_008430a0* dest)
{
    while (first != last)
        *--dest = *--last;
    return dest;
}
