// src: SDK [0x00939254]
extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer(void* hFile, long lDistanceToMove, long* lpDistanceToMoveHigh, unsigned long dwMoveMethod);

// src: GUESS (confidence: low)
class FileStream_0046d460 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    // src: GUESS (confidence: low)
    virtual long Seek(long lOffset, unsigned long uiMethod);
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    // src: GUESS (confidence: low)
    virtual unsigned long OnSeekFailed();
    virtual void Slot09();
    virtual void Slot10();
    // src: GUESS (confidence: low)
    virtual bool IsBusy();

    int m_i04;                          // +0x004
    // src: GUESS (confidence: low)
    void* m_hFile;                      // +0x008
    // src: GUESS (confidence: low)
    FileStream_0046d460* m_pInner;      // +0x00c
    unsigned char m_pad10[0x230 - 0x10];
    // src: GUESS (confidence: low)
    unsigned long m_uiPosition;         // +0x230
};

// src: GUESS (confidence: low) [0x0046d460]
long FileStream_0046d460::Seek(long lOffset, unsigned long uiMethod)
{
    if (m_hFile == 0)
        return 0;
    if (IsBusy())
        return -1;
    if (m_pInner)
        return m_pInner->Seek(lOffset, uiMethod);
    if (uiMethod == 0)
    {
        unsigned long uiPosition = m_uiPosition;
        if ((unsigned long)lOffset == uiPosition)
            return uiPosition;
    }
    unsigned long uiResult = SetFilePointer(m_hFile, lOffset, 0, uiMethod);
    if (uiResult == 0xffffffff)
        uiResult = OnSeekFailed();
    m_uiPosition = uiResult;
    return uiResult;
}
