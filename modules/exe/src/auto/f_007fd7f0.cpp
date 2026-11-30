// c5d-cflags: -/GL +/Od
// src: GUESS (confidence: low)
struct ClassifiedObject_007fd7f0 {
    char m_00[0x68];
    unsigned int m_flags;
    char m_6c[0xe8 - 0x6c];
    int m_e8;
};

// src: GUESS (confidence: low) [0x007fd7f0]
int GetCategory_007fd7f0(ClassifiedObject_007fd7f0* obj)
{
    int kind = (obj->m_e8 & 0xff00) >> 8;
    if ((obj->m_flags & 0x8000000) || kind == 1)
        return 1;
    else if ((obj->m_flags & 0x40000000) || kind == 2)
        return 2;
    else if (kind == 4)
        return 4;
    else if (kind == 3)
        return 3;
    else if (kind == 0)
        return 0;
    return 0;
}
