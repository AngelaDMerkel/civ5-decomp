// The sink a buffer is flushed to; its vtable slot 19 writes raw bytes.
// src: GUESS (confidence: low)
class Sink_00490b00 {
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
    virtual void Slot18();
    // src: GUESS (confidence: medium)
    virtual int Write(const char* pData, unsigned int uiSize);
};

// A double-buffered writer (vtable 0x00a1a728).
// src: GUESS (confidence: low)
class Vtbl_00a1a728 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    // Writes what is pending in the current buffer to pSink and resets it.
    // src: GUESS 0x00490b00 (confidence: medium)
    virtual int Flush(Sink_00490b00* pSink);

private:
    char m_pad04[0x0c];
    // src: GUESS (confidence: medium)
    unsigned int m_uiEnd;        // +0x10
    // src: GUESS (confidence: medium)
    unsigned int m_uiPos;        // +0x14
    int m_pad18;
    // src: GUESS (confidence: medium)
    char* m_apBuffers[2];        // +0x1c
    // src: GUESS (confidence: medium)
    unsigned int m_uiCurrent;    // +0x24
};

int Vtbl_00a1a728::Flush(Sink_00490b00* pSink)
{
    int iResult = 0;
    if (m_uiPos <= m_uiEnd) {
        unsigned int uiSize = m_uiEnd - m_uiPos;
        if (uiSize != 0) {
            iResult = pSink->Write(m_apBuffers[m_uiCurrent] + m_uiPos, uiSize);
            m_uiPos += uiSize;
            m_uiCurrent ^= 1;
        }
    }
    m_uiCurrent ^= 1;
    m_uiEnd = 0;
    m_uiPos = 0;
    return iResult;
}
