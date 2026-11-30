// src: GUESS (confidence: low)
struct Item24_0067cc10 {
    unsigned char m_data[24];
};

// src: GUESS (confidence: low)
struct ItemArena_0067cc10 {
    unsigned char m_pad0[0x97c0];
    // src: GUESS (confidence: low)
    Item24_0067cc10* m_pItems;  // +0x97c0
    // src: GUESS (confidence: low)
    unsigned int m_uiUsed;      // +0x97c4
    // src: GUESS (confidence: low)
    unsigned int m_uiCapacity;  // +0x97c8

    bool Allocate(Item24_0067cc10** ppItems, unsigned int* puiFirst, unsigned int uiCount);
};

// src: GUESS (confidence: low) [0x0067cc10]
bool ItemArena_0067cc10::Allocate(Item24_0067cc10** ppItems, unsigned int* puiFirst, unsigned int uiCount)
{
    if (m_uiUsed + uiCount >= m_uiCapacity)
    {
        *ppItems = 0;
        *puiFirst = 0;
        return false;
    }
    *ppItems = &m_pItems[m_uiUsed];
    *puiFirst = m_uiUsed;
    m_uiUsed += uiCount;
    return true;
}
