// src: GUESS (confidence: low)
class RefCounted_0087dfb0
{
public:
    virtual ~RefCounted_0087dfb0();

    void DecRef()
    {
        if (--m_refCount <= 0)
            delete this;
    }

    // src: GUESS (confidence: low)
    int m_refCount;
};

// src: GUESS (confidence: low)
struct RefPtr_0087dfb0
{
    RefPtr_0087dfb0() : m_ptr(0) {}

    void Release()
    {
        if (m_ptr)
        {
            m_ptr->DecRef();
            m_ptr = 0;
        }
    }

    RefCounted_0087dfb0* m_ptr;
};

// src: GUESS (confidence: low)
class TexTransform_0087dfb0
{
public:
    TexTransform_0087dfb0();

    void Reset()
    {
        m_values[0] = 0.0f;
        m_values[1] = 0.0f;
        m_values[2] = 0.0f;
        m_values[3] = 0.0f;
        m_values[4] = 1.0f;
        m_values[5] = 0.0f;
        m_values[6] = 0.0f;
        m_values[7] = 0.0f;
        m_values[8] = 1.0f;
        m_source.Release();
    }

    // src: GUESS (confidence: low)
    float m_values[9];
    // src: GUESS (confidence: low)
    RefPtr_0087dfb0 m_source;   // +0x24
};

// src: GUESS (confidence: low)
TexTransform_0087dfb0::TexTransform_0087dfb0()
{
    Reset();
    Reset();
}
