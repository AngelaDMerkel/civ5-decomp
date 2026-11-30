#include <windows.h>

// src: GUESS (confidence: low) [0x009c9114]
class Timer_00841550
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    // src: GUESS (confidence: low) [0x00841550]
    virtual double GetSeconds();

    char m_pad04[0x40];
    LARGE_INTEGER m_kFrequency;
    LARGE_INTEGER m_kStart;
};

double Timer_00841550::GetSeconds()
{
    if (m_kFrequency.QuadPart == 0) {
        QueryPerformanceFrequency(&m_kFrequency);
        QueryPerformanceCounter(&m_kStart);
    }
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    LONGLONG elapsed = now.QuadPart - m_kStart.QuadPart;
    return (double)elapsed / (double)m_kFrequency.QuadPart;
}
