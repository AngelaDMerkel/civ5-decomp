#include "FStringW.h"

// src: SDK [0x00939248]
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

// src: GUESS (confidence: low)
class OwnedObject_0046cc70 {
public:
    virtual ~OwnedObject_0046cc70();
};

// src: GUESS (confidence: low)
template <class T>
inline void SafeDelete_0046cc70(T*& p)
{
    delete p;
    p = 0;
}

// src: GUESS (confidence: low)
struct FileJob_0046cc70 {
    unsigned char m_pad0[8];
    // src: GUESS (confidence: low)
    void* m_hFile;                    // +0x08
    // src: GUESS (confidence: low)
    OwnedObject_0046cc70* m_pObject;  // +0x0c
    // src: GUESS (confidence: low)
    FStringW m_strPath;               // +0x10

    int Close();
};

// src: GUESS (confidence: low) [0x0046cc70]
int FileJob_0046cc70::Close()
{
    if (m_pObject != 0)
    {
        SafeDelete_0046cc70(m_pObject);
    }
    if (m_hFile != 0)
    {
        CloseHandle(m_hFile);
        m_hFile = 0;
    }
    if (m_strPath.GetLength() != 0)
    {
        m_strPath.m_pszData[0] = 0;
        ((FStringW::Header*)m_strPath.m_pszData - 1)->m_iLength = 0;
    }
    return 0;
}
