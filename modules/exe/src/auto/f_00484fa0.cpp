// c5d-cflags: -/EHsc
// Destructor of the counting reader (vtable 0x00a1b510): closes and deletes its source.

// src: GUESS (confidence: low) [0x00484fa0]
class Source_00484fa0 {
public:
    virtual ~Source_00484fa0();
    virtual void Slot01();
    virtual void Slot02();
    // src: GUESS (confidence: low) [0x00484fa0]
    virtual int Close();
};

// src: GUESS (confidence: low) [0x00484fa0]
struct SourceHolder_00484fa0 {
    ~SourceHolder_00484fa0() {
        delete m_p;
        m_p = 0;
    }

    Source_00484fa0* m_p;
};

// src: GUESS (confidence: low) [0x00a1a928]
class ReaderBase_00484fa0 {
public:
    virtual ~ReaderBase_00484fa0() {}

    bool m_bEnabled;
    int m_iCount;
    int m_c;
    int m_10;
};

// src: GUESS (confidence: low) [0x00a1b510]
class Reader_00484fa0 : public ReaderBase_00484fa0 {
public:
    // src: GUESS (confidence: low) [0x00484fa0]
    virtual ~Reader_00484fa0();

    // src: GUESS (confidence: medium) [0x00484fa0]
    SourceHolder_00484fa0 m_source;
};

Reader_00484fa0::~Reader_00484fa0() {
    if (m_source.m_p != 0) {
        m_source.m_p->Close();
    }
}
