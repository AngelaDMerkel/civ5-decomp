// src: GUESS (confidence: medium) [0x00541b10]
struct PairF8_00541b10
{
    float m_a;
    float m_b;

    bool operator<(const PairF8_00541b10& rhs) const
    {
        if (m_b < rhs.m_b)
            return true;
        if (rhs.m_b < m_b)
            return false;
        return m_a < rhs.m_a;
    }
};

// src: GUESS (confidence: medium) [0x00541b10]
void PushHeap_00541b10(PairF8_00541b10* first, int hole, int top, PairF8_00541b10 val)
{
    for (int idx = (hole - 1) / 2; top < hole && *(first + idx) < val; idx = (hole - 1) / 2)
    {
        *(first + hole) = *(first + idx);
        hole = idx;
    }
    *(first + hole) = val;
}
