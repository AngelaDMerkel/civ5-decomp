#pragma once
#include <windows.h>
#include <new>

// Two linear 4 MB buffers used on alternate frames; allocations are claimed
// with an interlocked add and start with a 16-byte header.

// src: GUESS (confidence: low)
struct FrameBlockHeader_004c4620
{
    FrameBlockHeader_004c4620(int iSize, int iType) : m_iSize(iSize), m_iType(iType), m_iNext(0), m_iUser(0) {}

    int m_iSize;
    int m_iType;
    int m_iNext;
    int m_iUser;
};

// src: GUESS (confidence: low)
struct FrameBuffer_004c4620
{
    volatile LONG m_lUsed;
    char m_pad04[0x7c];
    char m_aData[0x400000];
};

// src: GUESS (confidence: low)
struct FrameCommandA_004c4620
{
    FrameCommandA_004c4620() : m_a(0), m_b(0), m_c(0) {}

    int m_a;
    int m_b;
    int m_c;
};

// src: GUESS (confidence: low)
struct FrameCommandB_004c4620
{
    FrameCommandB_004c4620() : m_a(0), m_b(0), m_c(0) {}

    int m_a;
    int m_b;
    int m_c;
};

// src: GUESS (confidence: low)
struct FrameCommandC_004c4620
{
    FrameCommandC_004c4620() : m_iKind(3), m_iValue(0) {}

    int m_iKind;
    int m_iValue;
};

// src: GUESS (confidence: low)
struct FrameCommandD_004c4620
{
    FrameCommandD_004c4620() : m_bEnable(true), m_bA(false), m_bB(false) {}

    bool m_bEnable;
    bool m_bA;
    bool m_bB;
};

// src: GUESS (confidence: low)
struct FrameCommandE_004c4620
{
    FrameCommandE_004c4620() : m_iTarget(0), m_fValue(0.0f) {}

    int m_iTarget;
    float m_fValue;
};

// src: GUESS (confidence: low)
struct FrameRecord190_004c4620
{
    int m_aData[0x64];
};

// src: GUESS (confidence: low)
struct FrameRecordA0_004c4620
{
    int m_aData[0x28];
};


// src: GUESS (confidence: low)
struct FrameRecord10_004c4620
{
    int m_aData[4];
};

// src: GUESS (confidence: low)
struct FrameRecord80_004c4620
{
    int m_aData[0x20];
};

// src: GUESS (confidence: low)
struct FrameCommandPair16_004c4620
{
    FrameCommandPair16_004c4620() : m_sA(0), m_sB(0) {}

    short m_sA;
    short m_sB;
};

// src: GUESS (confidence: low)
struct FrameCommandG_004c4620
{
    FrameCommandG_004c4620() : m_fX(0.0f), m_fY(0.0f), m_fZ(0.0f) {}

    int m_iUnused;
    FrameCommandPair16_004c4620 m_kPair;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: GUESS (confidence: low)
struct FrameTextCommand_004c4620
{
    FrameTextCommand_004c4620() : m_iLength(0), m_bWide(false) {}

    char m_szText[0x100];
    int m_iLength;
    bool m_bWide;
};

// src: GUESS (confidence: low)
struct FrameRectCommand_004c4620
{
    FrameRectCommand_004c4620() : m_sA(0), m_sB(0) {}

    char m_pad00[0x40];
    short m_sA;
    short m_sB;
};

// src: GUESS (confidence: low)
struct FrameCommandF_004c4620
{
    FrameCommandF_004c4620() : m_a(0), m_b(0), m_c(0), m_d(0), m_e(0), m_f(0) {}

    int m_a;
    int m_b;
    int m_c;
    int m_d;
    int m_e;
    int m_f;
};

// src: GUESS (confidence: low)
struct FrameIndexPair_004c4620
{
    FrameIndexPair_004c4620() : m_iFirst(-1), m_iSecond(-1) {}

    int m_iFirst;
    int m_iSecond;
};

// src: GUESS (confidence: low)
struct FrameScaleFlag_004c4620
{
    FrameScaleFlag_004c4620() : m_fScale(0.0f), m_bVisible(true) {}

    float m_fScale;
    bool m_bVisible;
};

// src: GUESS (confidence: low)
struct FrameCommandH_004c4620
{
    FrameCommandH_004c4620()
        : m_fA(0.0f), m_fB(0.0f), m_fC(0.0f), m_fD(0.0f), m_fE(0.0f), m_fF(0.0f),
          m_fG(0.0f), m_fH(0.0f), m_fI(0.0f), m_fJ(0.0f), m_fK(0.0f), m_fL(0.0f),
          m_iCount(1), m_bEnabled(true)
    {
    }

    char m_aRaw[0x58];
    FrameScaleFlag_004c4620 m_kScale;  // +0x58
    FrameIndexPair_004c4620 m_kRange;  // +0x60
    float m_fA;         // +0x68
    float m_fB;
    float m_fC;
    float m_fD;
    float m_fE;
    float m_fF;
    float m_fG;
    float m_fH;
    float m_fI;
    float m_fJ;
    float m_fK;
    float m_fL;         // +0x94
    int m_iCount;       // +0x98
    bool m_bEnabled;    // +0x9c
};

// src: GUESS (confidence: low)
struct FrameRecord314_004c4620
{
    int m_aData[0xc5];
};

// src: GUESS (confidence: low)
class FrameAllocator_004c4620
{
public:
    // src: GUESS (confidence: low) [0x004c4620]
    FrameCommandA_004c4620* AllocCommandA();
    // src: GUESS (confidence: low) [0x004c4680]
    FrameCommandB_004c4620* AllocCommandB();
    // src: GUESS (confidence: low) [0x004bc0d0]
    FrameCommandC_004c4620* AllocCommandC();
    // src: GUESS (confidence: low) [0x004c1c70]
    FrameCommandD_004c4620* AllocCommandD();
    // src: GUESS (confidence: low) [0x004960e0]
    FrameCommandE_004c4620* AllocCommandE();
    // src: GUESS (confidence: low) [0x006cc3b0]
    FrameCommandG_004c4620* AllocCommandG();
    // src: GUESS (confidence: low) [0x004c45c0]
    FrameCommandF_004c4620* AllocCommandF();
    // src: GUESS (confidence: low) [0x004c4500]
    FrameCommandH_004c4620* AllocCommandH();
    // src: GUESS (confidence: low) [0x00666270]
    FrameRecord314_004c4620* AllocRecord314();
    // src: GUESS (confidence: low) [0x004c1b00]
    FrameCommandPair16_004c4620* AllocPair6f();
    // src: GUESS (confidence: low) [0x004c1b60]
    FrameCommandPair16_004c4620* AllocPair6c();
    // src: GUESS (confidence: low) [0x004c1bc0]
    FrameCommandPair16_004c4620* AllocPair6e();
    // src: GUESS (confidence: low) [0x0059cdc0]
    FrameTextCommand_004c4620* AllocText();
    // src: GUESS (confidence: low) [0x0067b0e0]
    FrameRectCommand_004c4620* AllocRect();

    // src: GUESS (confidence: low) [0x006f6560]
    struct FrameRecord190_004c4620* PushRecord190(const struct FrameRecord190_004c4620& kRecord);
    // src: GUESS (confidence: low) [0x006f6800]
    struct FrameRecordA0_004c4620* PushRecordA0(const struct FrameRecordA0_004c4620& kRecord);
    // src: GUESS (confidence: low) [0x006f65c0]
    struct FrameRecord10_004c4620* PushRecord10(const struct FrameRecord10_004c4620& kRecord);
    // src: GUESS (confidence: low) [0x006f6620]
    struct FrameRecord10_004c4620* PushRecord10Type6C(const struct FrameRecord10_004c4620& kRecord);
    // src: GUESS (confidence: low) [0x006f6680]
    struct FrameRecord10_004c4620* PushRecord10Type6D(const struct FrameRecord10_004c4620& kRecord);
    // src: GUESS (confidence: low) [0x006f66e0]
    struct FrameRecord10_004c4620* PushRecord10Type6F(const struct FrameRecord10_004c4620& kRecord);
    // src: GUESS (confidence: low) [0x006f68c0]
    struct FrameRecord80_004c4620* PushRecord80(const struct FrameRecord80_004c4620& kRecord);

    template <class T>
    T* PushCopy(const T& kValue, int iSize, int iType)
    {
        FrameBuffer_004c4620& b = m_aBuffers[m_iFrame & 1];
        LONG off = InterlockedExchangeAdd(&b.m_lUsed, iSize);
        char* p = b.m_aData + off;
        new (p) FrameBlockHeader_004c4620(iSize, iType);
        T* t = (T*)(p + sizeof(FrameBlockHeader_004c4620));
        *t = kValue;
        return t;
    }

    template <class T>
    T* Alloc(int iSize, int iType)
    {
        FrameBuffer_004c4620& b = m_aBuffers[m_iFrame & 1];
        LONG off = InterlockedExchangeAdd(&b.m_lUsed, iSize);
        char* p = b.m_aData + off;
        new (p) FrameBlockHeader_004c4620(iSize, iType);
        return new (p + sizeof(FrameBlockHeader_004c4620)) T();
    }

    FrameBuffer_004c4620 m_aBuffers[2];
    int m_iFrame;
};
