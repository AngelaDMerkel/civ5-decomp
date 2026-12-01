// src: GUESS (confidence: medium) [0x0087ded0]
struct RefCounted87ded0 {
    virtual ~RefCounted87ded0() {}
    int m_refCount;
    void AddRef() { ++m_refCount; }
    void Release() {
        if (--m_refCount <= 0) {
            delete this;
        }
    }
};

// src: GUESS (confidence: medium) [0x0087ded0]
struct Data87ded0 {
    int v[9];
};

// src: GUESS (confidence: medium) [0x0087ded0]
class Obj87ded0 {
public:
    Data87ded0 m_data;
    RefCounted87ded0* m_ptr;

    Obj87ded0& operator=(const Obj87ded0& rhs);
};

// src: GUESS (confidence: medium) [0x0087ded0]
Obj87ded0& Obj87ded0::operator=(const Obj87ded0& rhs) {
    m_data = rhs.m_data;
    if (m_ptr != rhs.m_ptr) {
        if (rhs.m_ptr) {
            rhs.m_ptr->AddRef();
        }
        if (m_ptr) {
            m_ptr->Release();
        }
        m_ptr = rhs.m_ptr;
    }
    return *this;
}
