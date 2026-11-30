// Counting reader (vtable 0x00a1b510), slot 18: closes and deletes the source;
// true when there was none or it closed cleanly.

// src: GUESS (confidence: low) [0x00484dd0]
class Source_00484dd0 {
public:
    virtual ~Source_00484dd0();
    virtual void Slot01();
    virtual void Slot02();
    // src: GUESS (confidence: low) [0x00484dd0]
    virtual int Close();
};

// src: GUESS (confidence: low) [0x00484dd0]
struct SourceHolder_00484dd0 {
    bool IsSet() const { return m_p != 0; }
    void Reset() {
        delete m_p;
        m_p = 0;
    }

    Source_00484dd0* m_p;
};

// src: GUESS (confidence: low) [0x00a1b510]
class Reader_00484dd0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    // src: GUESS (confidence: low) [0x00484dd0]
    virtual bool CloseSource();

    char m_pad04[0x10];
    // src: GUESS (confidence: medium) [0x00484dd0]
    SourceHolder_00484dd0 m_source;
};

bool Reader_00484dd0::CloseSource() {
    bool bOk = true;
    if (m_source.IsSet()) {
        bOk = m_source.m_p->Close() == 0;
    }
    m_source.Reset();
    return bOk;
}
