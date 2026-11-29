// The stream a reader pulls from: slot 17 marks the end, slot 18 reads.
// src: GUESS (confidence: low)
class Source_00484e10 {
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
    // src: GUESS (confidence: low)
    virtual void OnShortRead();
    // src: GUESS (confidence: medium)
    virtual unsigned int Read(void* pBuffer, unsigned int uiSize);
};

// A reader over a Source_00484e10 that counts what it reads (vtable 0x00a1b510).
// src: GUESS (confidence: low)
class Unk_00b89800 {
public:
    virtual void Slot00();
    // Reads up to uiSize bytes into pBuffer and returns how many were read.
    // src: GUESS 0x00484e10 (confidence: medium)
    virtual unsigned int Read(unsigned int uiSize, void* pBuffer);

private:
    char m_pad04[0x08];
    // src: GUESS (confidence: low)
    unsigned int m_uiTotalRead;     // +0x0c
    // src: GUESS (confidence: low)
    unsigned int m_uiPosition;      // +0x10
    // src: GUESS (confidence: medium)
    Source_00484e10* m_pSource;     // +0x14
};

unsigned int Unk_00b89800::Read(unsigned int uiSize, void* pBuffer)
{
    if (m_pSource == 0 || uiSize == 0 || pBuffer == 0) {
        return 0;
    }
    unsigned int uiRead = m_pSource->Read(pBuffer, uiSize);
    m_uiTotalRead += uiRead;
    m_uiPosition += uiRead;
    if (uiRead < uiSize) {
        m_pSource->OnShortRead();
    }
    return uiRead;
}
