#include <windows.h>

// A file wrapper over a Win32 handle (five file classes share this method).
// src: GUESS (confidence: low)
class FileStream_0046d520 {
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
    // src: GUESS (confidence: medium)
    virtual void Seek(int iOffset, int iOrigin);
    // Cuts the file off at iSize and rewinds.
    // src: GUESS 0x0046d520 (confidence: medium)
    virtual void Truncate(int iSize);

private:
    int m_pad04;
    // src: GUESS (confidence: high)
    HANDLE m_hFile;          // +0x008
    char m_pad0c[0x220];
    // src: GUESS (confidence: high)
    DWORD m_uiFileSize;      // +0x22c
};

void FileStream_0046d520::Truncate(int iSize)
{
    if (m_hFile != 0) {
        Seek(iSize, 0);
        SetEndOfFile(m_hFile);
        Seek(0, 0);
        m_uiFileSize = GetFileSize(m_hFile, 0);
    }
}
