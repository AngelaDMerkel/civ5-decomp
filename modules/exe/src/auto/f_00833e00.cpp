#include <utility>

// src: GUESS (confidence: low)
struct DoubleBuffered_00833e00 {
    // src: GUESS (confidence: low)
    int m_iBack0;          // +0x0000
    unsigned char m_pad4[0x14 - 0x4];
    // src: GUESS (confidence: low)
    int m_iBack1;          // +0x0014
    unsigned char m_pad18[0x24 - 0x18];
    // src: GUESS (confidence: low)
    int m_iBack2;          // +0x0024
    unsigned char m_pad28[0x40 - 0x28];
    // src: GUESS (confidence: low)
    int m_iFrameId;        // +0x0040
    unsigned char m_pad44[0x58 - 0x44];
    // src: GUESS (confidence: low)
    int m_iA0;             // +0x0058
    // src: GUESS (confidence: low)
    int m_iB0;             // +0x005c
    // src: GUESS (confidence: low)
    int m_iA1;             // +0x0060
    // src: GUESS (confidence: low)
    int m_iB1;             // +0x0064
    unsigned char m_pad68[0x2068 - 0x68];
    // src: GUESS (confidence: low)
    int m_iFront2;         // +0x2068
    // src: GUESS (confidence: low)
    int m_iFront0;         // +0x206c
    // src: GUESS (confidence: low)
    int m_iFront1;         // +0x2070
    // src: GUESS (confidence: low)
    int m_iFrontFrameId;   // +0x2074

    void SwapBuffers();
};

// src: GUESS (confidence: low) [0x00833e00]
void DoubleBuffered_00833e00::SwapBuffers()
{
    m_iFrontFrameId = m_iFrameId;
    std::swap(m_iFront1, m_iBack1);
    std::swap(m_iBack0, m_iFront0);
    std::swap(m_iFront2, m_iBack2);
    std::swap(m_iA1, m_iA0);
    std::swap(m_iB1, m_iB0);
}
