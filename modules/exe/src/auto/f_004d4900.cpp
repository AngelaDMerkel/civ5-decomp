// Video playback: reports finished once the DirectShow stream position (in
// media time) reaches the stored end time, or when skipping is forced.

// src: SDK (DirectShow)
struct GUID_004d4900 {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

// src: SDK (DirectShow) [0x009c7cc8]
extern const GUID_004d4900 TIME_FORMAT_MEDIA_TIME_009c7cc8;

// Only the slots this file calls are named; the rest keep the vtable layout.
// src: SDK (DirectShow)
struct IMediaSeeking_004d4900 {
    virtual void __stdcall Slot00() = 0;
    virtual void __stdcall Slot01() = 0;
    virtual void __stdcall Slot02() = 0;
    virtual void __stdcall Slot03() = 0;
    virtual void __stdcall Slot04() = 0;
    virtual void __stdcall Slot05() = 0;
    virtual void __stdcall Slot06() = 0;
    virtual void __stdcall Slot07() = 0;
    virtual void __stdcall Slot08() = 0;
    virtual void __stdcall Slot09() = 0;
    virtual void __stdcall Slot10() = 0;
    virtual void __stdcall Slot11() = 0;
    virtual long __stdcall GetCurrentPosition(__int64* pCurrent) = 0;
    virtual long __stdcall ConvertTimeFormat(__int64* pTarget, const GUID_004d4900* pTargetFormat,
                                             __int64 source, const GUID_004d4900* pSourceFormat) = 0;
};

// src: GUESS (confidence: low)
struct EngineOwner_0076c380 {
    char m_000[0x938];
    unsigned char m_938;
};

// src: GUESS (confidence: medium) [0x00b49338]
extern EngineOwner_0076c380* g_pEngineOwner_00cc8e74;

// src: GUESS (confidence: low)
struct MoviePlayer_004d4900 {
    char m_00[0x20];
    IMediaSeeking_004d4900* m_pSeeking;
    char m_24[0x2c - 0x24];
    bool m_finished;
    char m_2d[2];
    bool m_2f;
    bool m_30;
    char m_31[0x38 - 0x31];
    __int64 m_endTime;

    bool IsFinished();
};

// src: GUESS (confidence: low) [0x004d4900]
bool MoviePlayer_004d4900::IsFinished()
{
    if (m_finished || (g_pEngineOwner_00cc8e74->m_938 & 1))
        return true;
    if (!m_30 || m_pSeeking == 0 || !m_2f)
        return false;
    __int64 current;
    m_pSeeking->GetCurrentPosition(&current);
    __int64 position;
    m_pSeeking->ConvertTimeFormat(&position, &TIME_FORMAT_MEDIA_TIME_009c7cc8, current, 0);
    if (position >= m_endTime)
    {
        m_finished = true;
        return true;
    }
    return false;
}
