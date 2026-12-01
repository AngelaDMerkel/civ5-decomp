// src: GUESS (confidence: medium) [0x00541ca0]
struct Struct541ca0A {
    unsigned char pad[0xc];
    int m_c;
    int m_10;
};

// src: GUESS (confidence: medium) [0x00541ca0]
struct Struct541ca0B {
    unsigned char pad[0x28];
    int m_28;
    unsigned char pad2[4];
    const unsigned char* m_data;
    int m_len;
};

// src: GUESS (confidence: medium) [0x00541ca0]
int Compute541ca0(const Struct541ca0A* a, const Struct541ca0B* b) {
    int sum = 0;
    for (unsigned int i = 0; i < (unsigned int)b->m_len; ++i) {
        sum += b->m_data[i];
    }
    return (a->m_c + a->m_10) * sum + b->m_28 + 4;
}
