// src: GUESS (confidence: low)
struct UnkTable_008e8d50
{
    unsigned short m_base;      // +0x00
    unsigned short m_limit;     // +0x02
    unsigned short m_size;      // +0x04
    unsigned short m_step;      // +0x06
    unsigned short m_pad08;
    unsigned short m_count;     // +0x0a
    unsigned short m_lastCount; // +0x0c
    unsigned short m_pad0e[3];
    unsigned short* m_weights;  // +0x14
    char m_pad18[0x50 - 0x18];
    unsigned short m_table[1];  // +0x50

    void Rebuild();
};

// src: GUESS 0x008e8d50 (confidence: low)
void UnkTable_008e8d50::Rebuild()
{
    unsigned int scale = 0x20000 / (int)m_base;
    unsigned int sum = ((m_weights[0] * scale) >> 3) + 0x8000;
    m_table[0] = 0x8000;
    unsigned short* out = &m_table[1];
    *out = (unsigned short)sum;
    for (unsigned int i = 1; i <= m_count; i++)
    {
        sum += (m_weights[i] * scale) >> 3;
        *++out = (unsigned short)sum;
    }
    unsigned short size = m_size;
    unsigned int step2 = m_step * 2;
    if (step2 > size)
    {
        m_limit = m_base + size;
    }
    else
    {
        m_step = (unsigned short)step2;
        m_limit = m_base + m_step;
    }
    m_lastCount = m_count;
    m_table[m_count + 1] = 0xc000;
}
