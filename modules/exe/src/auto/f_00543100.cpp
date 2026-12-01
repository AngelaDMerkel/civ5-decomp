// c5d-cflags: -/arch:SSE2
// src: GUESS (confidence: medium) [0x00543100]
struct Elem16_00543100
{
    unsigned int m_f0;
    unsigned int m_f4;
    unsigned int m_f8;
    unsigned int m_fc;
};

// c5d-cflags: -/arch:SSE2
// src: GUESS (confidence: medium) [0x00543100]
Elem16_00543100* Partition_00543100(Elem16_00543100* first, Elem16_00543100* last, unsigned int val)
{
    for (;;)
    {
        for (; first != last; ++first)
        {
            if (first->m_f8 == val && first->m_fc == val)
                break;
        }
        if (first == last)
            break;
        do
        {
            if (first == --last)
                return first;
        } while (last->m_f8 == val && last->m_fc == val);
        Elem16_00543100 tmp = *first;
        *first = *last;
        *last = tmp;
        ++first;
    }
    return first;
}
