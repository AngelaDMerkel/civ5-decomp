// Removes the entry at an index from an inline array, shifting the later ones down.

// src: GUESS (confidence: low)
class InlineArray_00823db0
{
public:
    // src: GUESS (confidence: medium) [0x00823db0]
    void RemoveAt(unsigned int index);

    char m_pad00[8];
    // src: GUESS (confidence: low)
    unsigned int m_size : 31;    // +0x08
    // src: GUESS (confidence: low)
    unsigned int m_flag : 1;
    // src: GUESS (confidence: low)
    int m_items[1];              // +0x0c
};

void InlineArray_00823db0::RemoveAt(unsigned int index)
{
    --m_size;
    for (unsigned int i = index; i <= m_size; ++i)
        m_items[i] = m_items[i + 1];
}
