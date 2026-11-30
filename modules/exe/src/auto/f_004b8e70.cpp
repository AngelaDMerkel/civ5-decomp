// copy_backward over packed bit arrays (vector<bool>-style word + bit iterators).

// src: GUESS (confidence: low)
struct BitIter_004b8e70 {
    unsigned int* m_word;
    unsigned int m_bit;

    BitIter_004b8e70(unsigned int* word, unsigned int bit) : m_word(word), m_bit(bit) {}

    inline void Decrement()
    {
        if (m_bit != 0)
            --m_bit;
        else
        {
            --m_word;
            m_bit = 31;
        }
    }
};

// src: GUESS (confidence: low) [0x004b8e70]
BitIter_004b8e70 CopyBitsBackward_004b8e70(BitIter_004b8e70 first, BitIter_004b8e70 last, BitIter_004b8e70 dest)
{
    while (first.m_word != last.m_word || first.m_bit != last.m_bit)
    {
        last.Decrement();
        dest.Decrement();
        if (*last.m_word & (1u << last.m_bit))
            *dest.m_word |= 1u << dest.m_bit;
        else
            *dest.m_word &= ~(1u << dest.m_bit);
    }
    return dest;
}
