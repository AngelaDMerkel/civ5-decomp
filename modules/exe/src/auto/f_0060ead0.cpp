// src: GUESS (confidence: low)
struct Pair8_0060ead0
{
    int m_a;
    int m_b;
};

// src: GUESS (confidence: low)
class FixedPairArray_0060ead0
{
public:
    // src: GUESS (confidence: medium) [0x0060ead0]
    bool InsertAt(const Pair8_0060ead0& value, unsigned int index);

    int m_00;
    int m_04;
    unsigned int m_count : 31;
    unsigned int m_flag : 1;
    Pair8_0060ead0 m_items[1];
};

bool FixedPairArray_0060ead0::InsertAt(const Pair8_0060ead0& value, unsigned int index)
{
    for (unsigned int i = m_count; i > index; --i)
        m_items[i] = m_items[i - 1];
    m_count++;
    m_items[index] = value;
    return true;
}
