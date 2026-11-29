// src: GUESS (confidence: low)
class RefObject_00848440
{
public:
    virtual ~RefObject_00848440();

    // src: GUESS (confidence: low)
    int m_refCount;
};

// src: GUESS (confidence: low)
class Holder_00848440
{
public:
    virtual void v00();
    virtual void v01();
    // src: GUESS (confidence: low) [0x00848440]
    virtual bool Release();

    char m_pad4[0x18 - 4];
    // src: GUESS (confidence: low)
    RefObject_00848440* m_object;
};

bool Holder_00848440::Release()
{
    RefObject_00848440* object = m_object;
    if (object)
    {
        if (--object->m_refCount <= 0)
            delete object;
        m_object = 0;
    }
    return true;
}
