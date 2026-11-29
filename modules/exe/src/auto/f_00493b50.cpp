// One of the two halves of a double buffer: a count, then its data.
// src: GUESS (confidence: low)
struct Half_00493b50 {
    // src: GUESS (confidence: medium)
    unsigned int m_uiCount;
    char m_data[0x40007c];
};

// src: GUESS (confidence: low)
class DoubleBuffer_00493b50 {
public:
    // Starts the next frame's half empty and records the largest count seen.
    // src: GUESS 0x00493b50 (confidence: medium)
    void Swap();

private:
    Half_00493b50 m_aHalves[2];     // +0x000000
    // src: GUESS (confidence: medium)
    unsigned int m_uiFrame;         // +0x800100
    // src: GUESS (confidence: medium)
    unsigned int m_uiMaxCount;      // +0x800104
};

void DoubleBuffer_00493b50::Swap()
{
    ++m_uiFrame;
    m_aHalves[m_uiFrame & 1].m_uiCount = 0;
    unsigned int uiPrevious = m_aHalves[(m_uiFrame - 1) & 1].m_uiCount;
    m_uiMaxCount = m_uiMaxCount > uiPrevious ? m_uiMaxCount : uiPrevious;
}
