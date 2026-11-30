// c5d-cflags: -/EHsc
// Destructor: drops a reference on a ref-counted member.

// src: GUESS (confidence: low) [0x005679c0]
class RefObj_005679c0 {
public:
    virtual ~RefObj_005679c0();

    // src: GUESS (confidence: medium) [0x005679c0]
    void Release() {
        --m_iRefCount;
        if (m_iRefCount <= 0) {
            delete this;
        }
    }

    int m_iRefCount;
};

// src: GUESS (confidence: low) [0x005679c0]
class RefPtr_005679c0 {
public:
    ~RefPtr_005679c0() {
        if (m_p != 0) {
            m_p->Release();
        }
    }

    RefObj_005679c0* m_p;
};

// src: GUESS (confidence: low) [0x00a1b844]
class Unk_00b86914 {
public:
    virtual ~Unk_00b86914() {}
};

// src: GUESS (confidence: low) [0x005679c0]
class Unk_0095b4bc : public Unk_00b86914 {
public:
    // src: GUESS (confidence: low) [0x005679c0]
    ~Unk_0095b4bc();

    int m_4;
    int m_8;
    int m_c;
    RefPtr_005679c0 m_ref;
};

Unk_0095b4bc::~Unk_0095b4bc() {
    m_4 = 0;
}
