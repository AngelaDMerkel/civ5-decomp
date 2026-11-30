#include <vector>

// src: GUESS (confidence: low)
struct Buffers_004c8b20
{
    std::vector<unsigned char> m_aBuffers[2];
    int m_iFrame;
    int m_pad24[2];
    int m_iWritten;
    char m_pad30[0x1c];
};

// src: GUESS (confidence: low)
class Streams_004c8b20
{
public:
    // src: GUESS (confidence: low) [0x004c8b20]
    void ResetCurrent();

    int m_iCurrent;
    char m_pad004[0xc04];
    Buffers_004c8b20 m_aStreams[1];
};

void Streams_004c8b20::ResetCurrent()
{
    Buffers_004c8b20& s = m_aStreams[m_iCurrent];
    s.m_aBuffers[(s.m_iFrame - 1) & 1].clear();
    s.m_iWritten = 0;
}
